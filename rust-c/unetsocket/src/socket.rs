use crate::constants::{Protocol, Services, Topics};
use crate::messages::{
    AddressResolutionReq, AddressResolutionRsp, DatagramDeliveryNtf, DatagramNtf, DatagramReq,
    DatagramTransmissionNtf, Priority, RemoteMessageReq, Robustness, register_messages,
};
use fjage::messages::{ParameterReq, ParameterRsp};
use fjage::{
    AgentID, FjageError, FromValue, Gateway, GenericMessage, Message, Options, Performative,
    Result, Timeout,
};
use std::sync::atomic::{AtomicBool, AtomicI32, Ordering};
use std::sync::{Mutex, MutexGuard};
use std::time::{Duration, Instant};

const REQUEST_TIMEOUT: u64 = 5000;
const CANCELLED: i32 = -1;

/// How long `send()` waits.
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum SendMode {
    /// Sends the request and returns.
    NonBlocking,
    /// Waits for the node to accept the datagram, and, if reliability is
    /// asked for, until it is delivered.
    #[default]
    SemiBlocking,
    /// Waits until the datagram is transmitted or delivered.
    Blocking,
}

struct Attributes {
    local_protocol: Option<i32>,
    remote_address: Option<i32>,
    remote_protocol: i32,
    timeout: i64,
    send_mode: SendMode,
    ttl: Option<f32>,
    priority: Priority,
    robustness: Robustness,
    reliability: Option<bool>,
    route: Option<String>,
    mime_type: Option<String>,
    message_class: Option<String>,
    remote_recipient: Option<String>,
    mailbox: Option<String>,
    provider: Option<AgentID>,
    request_timeout: u64,
}

/// A socket to send and receive datagrams over an underwater network, through
/// a node running UnetStack.
///
/// A socket may be shared between threads, but only one thread at a time
/// should wait in `receive()`.
pub struct UnetSocket {
    gw: Gateway,
    attributes: Mutex<Attributes>,
    waiting: AtomicBool,
    receives: AtomicI32,
    closed: AtomicBool,
}

fn whole_millis(time: Duration) -> u64 {
    u64::try_from(time.as_nanos().div_ceil(1_000_000)).unwrap_or(u64::MAX)
}

fn carried(protocol: i32) -> bool {
    protocol == Protocol::DATA || (Protocol::USER..=Protocol::MAX).contains(&protocol)
}

impl UnetSocket {
    /// Opens a socket through the node at the given host name and TCP port.
    pub fn new(hostname: &str, port: u16) -> Result<UnetSocket> {
        UnetSocket::with_options(hostname, port, Options::default())
    }

    /// Opens a socket, with options for the gateway that it uses.
    pub fn with_options(hostname: &str, port: u16, options: Options) -> Result<UnetSocket> {
        register_messages();
        let gw = Gateway::with_options(hostname, port, options)?;
        gw.subscribe(&gw.topic(Topics::DATAGRAM));
        Ok(UnetSocket {
            gw,
            attributes: Mutex::new(Attributes {
                local_protocol: None,
                remote_address: None,
                remote_protocol: Protocol::DATA,
                timeout: -1,
                send_mode: SendMode::default(),
                ttl: None,
                priority: Priority::Normal,
                robustness: Robustness::Normal,
                reliability: None,
                route: None,
                mime_type: None,
                message_class: None,
                remote_recipient: None,
                mailbox: None,
                provider: None,
                request_timeout: REQUEST_TIMEOUT,
            }),
            waiting: AtomicBool::new(false),
            receives: AtomicI32::new(0),
            closed: AtomicBool::new(false),
        })
    }

    fn attributes(&self) -> MutexGuard<'_, Attributes> {
        self.attributes
            .lock()
            .unwrap_or_else(|poisoned| poisoned.into_inner())
    }

    /// Closes the socket and its gateway. Calls that are waiting, and later
    /// calls, fail with [`FjageError::GatewayClosed`].
    pub fn close(&self) {
        self.closed.store(true, Ordering::SeqCst);
        self.gw.close();
    }

    /// True once the socket or its gateway is closed, or the connection to
    /// the node is lost for good.
    pub fn is_closed(&self) -> bool {
        self.closed.load(Ordering::SeqCst)
            || self
                .gw
                .receive_if(|_: &ParameterRsp| false, Timeout::NonBlocking)
                .is_err()
    }

    /// Binds the socket to a protocol number, so that it receives only
    /// datagrams of that protocol. Returns false if the socket cannot carry
    /// the protocol.
    pub fn bind(&self, protocol: i32) -> bool {
        if carried(protocol) {
            self.attributes().local_protocol = Some(protocol);
        }
        carried(protocol)
    }

    /// Lets the socket receive datagrams of every protocol that it can carry.
    pub fn unbind(&self) {
        self.attributes().local_protocol = None;
    }

    pub fn is_bound(&self) -> bool {
        self.attributes().local_protocol.is_some()
    }

    /// Sets the destination address and protocol number that `send()` uses.
    /// Returns false if the address is negative or the socket cannot carry
    /// the protocol.
    pub fn connect(&self, to: i32, protocol: i32) -> bool {
        let valid = to >= 0 && carried(protocol);
        if valid {
            let mut attributes = self.attributes();
            attributes.remote_address = Some(to);
            attributes.remote_protocol = protocol;
        }
        valid
    }

    /// Clears the destination set by `connect()`.
    pub fn disconnect(&self) {
        let mut attributes = self.attributes();
        attributes.remote_address = None;
        attributes.remote_protocol = Protocol::DATA;
    }

    pub fn is_connected(&self) -> bool {
        self.attributes().remote_address.is_some()
    }

    /// The address of the node that the socket is opened through, or `None`
    /// if the node has no agent that knows it.
    pub fn local_address(&self) -> Result<Option<i32>> {
        let Some(node_info) = self.gw.agent_for_service(Services::NODE_INFO)? else {
            return Ok(None);
        };
        let req = ParameterReq {
            param: Some("address".into()),
            ..Default::default()
        };
        let rsp: ParameterRsp = self.answer(&node_info, &req)?;
        Ok(i32::from_value(&rsp.value))
    }

    /// The protocol number that the socket is bound to.
    pub fn local_protocol(&self) -> Option<i32> {
        self.attributes().local_protocol
    }

    /// The destination address set by `connect()`.
    pub fn remote_address(&self) -> Option<i32> {
        self.attributes().remote_address
    }

    /// The protocol number that `send()` uses.
    pub fn remote_protocol(&self) -> i32 {
        self.attributes().remote_protocol
    }

    /// The longest wait of `receive()` in milliseconds: 0 to not wait, and
    /// -1 to wait until a datagram arrives.
    pub fn timeout(&self) -> i64 {
        self.attributes().timeout
    }

    pub fn set_timeout(&self, millis: i64) {
        self.attributes().timeout = millis.max(-1);
    }

    pub fn send_mode(&self) -> SendMode {
        self.attributes().send_mode
    }

    pub fn set_send_mode(&self, mode: SendMode) {
        self.attributes().send_mode = mode;
    }

    /// The time to live of a datagram that is sent, in seconds.
    pub fn ttl(&self) -> Option<f32> {
        self.attributes().ttl
    }

    pub fn set_ttl(&self, seconds: Option<f32>) {
        self.attributes().ttl = seconds.filter(|ttl| !ttl.is_nan());
    }

    pub fn priority(&self) -> Priority {
        self.attributes().priority
    }

    pub fn set_priority(&self, priority: Priority) {
        self.attributes().priority = priority;
    }

    pub fn robustness(&self) -> Robustness {
        self.attributes().robustness
    }

    pub fn set_robustness(&self, robustness: Robustness) {
        self.attributes().robustness = robustness;
    }

    /// Whether a datagram is to be delivered reliably. `None` leaves the
    /// choice to the node.
    pub fn reliability(&self) -> Option<bool> {
        self.attributes().reliability
    }

    pub fn set_reliability(&self, reliability: Option<bool>) {
        self.attributes().reliability = reliability;
    }

    /// The route tag of a datagram that is sent.
    pub fn route(&self) -> Option<String> {
        self.attributes().route.clone()
    }

    pub fn set_route(&self, route: Option<&str>) {
        self.attributes().route = route.map(String::from);
    }

    /// The MIME type of the data. Setting it makes `send()` send a remote
    /// message, as setting the message class, remote recipient or mailbox does.
    pub fn mime_type(&self) -> Option<String> {
        self.attributes().mime_type.clone()
    }

    pub fn set_mime_type(&self, mime_type: Option<&str>) {
        self.attributes().mime_type = mime_type.map(String::from);
    }

    /// The class of the message that the data holds, for a remote message.
    pub fn message_class(&self) -> Option<String> {
        self.attributes().message_class.clone()
    }

    pub fn set_message_class(&self, message_class: Option<&str>) {
        self.attributes().message_class = message_class.map(String::from);
    }

    /// The name of the agent on the remote node that a remote message is for.
    pub fn remote_recipient(&self) -> Option<String> {
        self.attributes().remote_recipient.clone()
    }

    pub fn set_remote_recipient(&self, remote_recipient: Option<&str>) {
        self.attributes().remote_recipient = remote_recipient.map(String::from);
    }

    /// The mailbox on the remote node that a remote message is for.
    pub fn mailbox(&self) -> Option<String> {
        self.attributes().mailbox.clone()
    }

    pub fn set_mailbox(&self, mailbox: Option<&str>) {
        self.attributes().mailbox = mailbox.map(String::from);
    }

    /// The longest wait for the node to answer a request of the socket, in
    /// milliseconds.
    pub fn request_timeout(&self) -> u64 {
        self.attributes().request_timeout
    }

    pub fn set_request_timeout(&self, millis: u64) {
        self.attributes().request_timeout = millis;
    }

    /// The agent that datagrams are sent to. If none was set, the socket
    /// chooses one among the agents that provide the datagram service, and
    /// gives `None` if there are none.
    pub fn service_provider(&self) -> Result<Option<AgentID>> {
        if let Some(provider) = self.attributes().provider.clone() {
            return Ok(Some(provider));
        }
        let providers = self.gw.agents_for_service(Services::DATAGRAM)?;
        if providers.is_empty() {
            return Ok(None);
        }
        let mut provider = self
            .gw
            .agent_for_service(Services::REMOTE)?
            .filter(|remote| providers.contains(remote));
        for service in [
            Services::TRANSPORT,
            Services::ROUTING,
            Services::LINK,
            Services::PHYSICAL,
        ] {
            if provider.is_none() {
                provider = self.gw.agent_for_service(service)?;
            }
        }
        let provider = provider.or_else(|| providers.into_iter().next());
        self.attributes().provider = provider.clone();
        Ok(provider)
    }

    /// Sets the agent that datagrams are sent to. `None` lets the socket choose.
    pub fn set_service_provider(&self, provider: Option<AgentID>) {
        self.attributes().provider = provider.map(|agent| self.gw.agent(agent.name()));
    }

    /// Sends a datagram to the destination set by `connect()`. Returns false
    /// if the socket is not connected, or as `send_to()` does.
    pub fn send(&self, data: &[u8]) -> Result<bool> {
        let (to, protocol) = {
            let attributes = self.attributes();
            (attributes.remote_address, attributes.remote_protocol)
        };
        match to {
            Some(to) => self.send_to(data, to, protocol),
            None => Ok(false),
        }
    }

    /// Sends a datagram to a node address with a protocol number.
    ///
    /// Returns true if the node accepted the datagram and, depending on the
    /// send mode and reliability, transmitted or delivered it. Returns false
    /// if it could not be sent: the address is negative, the socket cannot
    /// carry the protocol, no agent provides the datagram service, or the
    /// node refused the datagram or failed to deliver it. Fails with
    /// [`FjageError::Timeout`] if the node does not answer.
    pub fn send_to(&self, data: &[u8], to: i32, protocol: i32) -> Result<bool> {
        if to < 0 || !carried(protocol) {
            return Ok(false);
        }
        let req = {
            let a = self.attributes();
            let remote =
                a.mime_type.is_some() || a.message_class.is_some() || a.remote_recipient.is_some() || a.mailbox.is_some();
            if remote && protocol != Protocol::DATA {
                return Ok(false);
            }
            let datagram = DatagramReq {
                data: Some(data.to_vec()),
                to,
                protocol,
                ttl: a.ttl.unwrap_or(f32::NAN),
                priority: a.priority,
                robustness: a.robustness,
                reliability: a.reliability,
                route: a.route.clone(),
                ..Default::default()
            };
            let req = if remote {
                let default = RemoteMessageReq::default();
                RemoteMessageReq {
                    message_id: datagram.message_id,
                    data: datagram.data,
                    to,
                    ttl: datagram.ttl,
                    priority: a.priority,
                    robustness: a.robustness,
                    reliability: a.reliability,
                    route: datagram.route,
                    mime_type: a.mime_type.clone().unwrap_or(default.mime_type),
                    message_class: a.message_class.clone(),
                    remote_recipient: a.remote_recipient.clone(),
                    mailbox: a.mailbox.clone(),
                    ..default
                }
                .encode()
            } else {
                datagram.encode()
            };
            req
        };
        self.send_encoded(req)
    }

    /// Sends a datagram request that the caller has built: a `DatagramReq`
    /// or one of its child classes in this library, such as `TxFrameReq`.
    ///
    /// The request is sent as it is, so the attributes of the socket do not
    /// apply to it, except the send mode. Its own reliability decides whether
    /// a semi-blocking send waits for delivery. A request without a recipient
    /// goes to the service provider of the socket.
    ///
    /// Returns as `send_to()` does, and false if the message is not a
    /// datagram request.
    pub fn send_request(&self, req: &impl Message) -> Result<bool> {
        self.send_encoded(req.encode())
    }

    fn send_encoded(&self, mut req: GenericMessage) -> Result<bool> {
        let protocol = req.get_as::<i32>("protocol").unwrap_or(Protocol::DATA);
        if !DatagramReq::accepts(req.class_name()) || !carried(protocol) {
            return Ok(false);
        }
        let Some(provider) = self.service_provider()? else {
            return Ok(false);
        };
        let provider = match &req.recipient {
            Some(recipient) => self.gw.agent(recipient.name()),
            None => provider,
        };
        req.recipient = Some(provider.clone());
        let send_mode = self.send_mode();
        let reliability = req.get_as::<bool>("reliability");
        if send_mode == SendMode::NonBlocking {
            return if provider.send(&req) {
                Ok(true)
            } else {
                Err(FjageError::GatewayClosed)
            };
        }
        let rsp: GenericMessage = self.answer(&provider, &req)?;
        if rsp.perf != Some(Performative::Agree) {
            return Ok(false);
        }
        if send_mode == SendMode::SemiBlocking && reliability != Some(true) {
            return Ok(true);
        }
        let ntf: Option<GenericMessage> =
            self.gw.receive_reply(&req.message_id, Timeout::Blocking)?;
        Ok(ntf.is_some_and(|ntf| {
            DatagramDeliveryNtf::accepts(ntf.class_name()) || DatagramTransmissionNtf::accepts(ntf.class_name())
        }))
    }

    /// Receives a datagram: one of the bound protocol, or, if the socket is
    /// not bound, of any protocol that a socket can carry.
    ///
    /// Waits until a datagram arrives, the timeout of the socket passes, or
    /// `cancel()` is called, and returns `None` in the last two cases.
    pub fn receive(&self) -> Result<Option<DatagramNtf>> {
        let timeout = self.timeout();
        let deadline = u64::try_from(timeout)
            .ok()
            .map(|millis| Instant::now() + Duration::from_millis(millis));
        let call = self.receives.fetch_add(1, Ordering::SeqCst).wrapping_add(1);
        self.waiting.store(true, Ordering::SeqCst);
        let received = self.receive_until(deadline, call);
        self.waiting.store(false, Ordering::SeqCst);
        received
    }

    fn receive_until(&self, deadline: Option<Instant>, call: i32) -> Result<Option<DatagramNtf>> {
        loop {
            let remaining = match deadline {
                None => Timeout::Blocking,
                Some(deadline) => Timeout::from(whole_millis(deadline.saturating_duration_since(Instant::now()))),
            };
            let Some(ntf) = self.gw.receive_by_type::<DatagramNtf>(remaining)? else {
                return Ok(None);
            };
            let protocol = ntf.protocol;
            if protocol == CANCELLED && ntf.sender.as_ref() == Some(self.gw.agent_id()) {
                if ntf.to == call {
                    return Ok(None);
                }
                continue;
            }
            if protocol == Protocol::DATA || protocol >= Protocol::USER {
                let bound = self.local_protocol();
                if bound.is_none() || bound == Some(protocol) {
                    return Ok(Some(ntf));
                }
            }
        }
    }

    /// Makes a `receive()` that is waiting return at once. Does nothing if
    /// none is waiting. The cancel travels through the node, so it has no
    /// effect while the connection to the node is down.
    pub fn cancel(&self) {
        if self.waiting.load(Ordering::SeqCst) {
            let ntf = DatagramNtf {
                protocol: CANCELLED,
                to: self.receives.load(Ordering::SeqCst),
                ..Default::default()
            };
            self.gw.agent_id().send(&ntf);
        }
    }

    /// The gateway that the socket uses, for access to the agents of the
    /// node. Closing it closes the socket.
    pub fn gateway(&self) -> &Gateway {
        &self.gw
    }

    /// An agent that provides a service, or `None` if there is none.
    pub fn agent_for_service(&self, service: &str) -> Result<Option<AgentID>> {
        self.gw.agent_for_service(service)
    }

    /// All the agents that provide a service.
    pub fn agents_for_service(&self, service: &str) -> Result<Vec<AgentID>> {
        self.gw.agents_for_service(service)
    }

    /// The agent of a given name.
    pub fn agent(&self, name: &str) -> AgentID {
        self.gw.agent(name)
    }

    /// The address of the node of a given name, or `None` if the name is not
    /// known.
    pub fn host(&self, node_name: &str) -> Result<Option<i32>> {
        let Some(resolver) = self.gw.agent_for_service(Services::ADDRESS_RESOLUTION)? else {
            return Ok(None);
        };
        let req = AddressResolutionReq {
            name: Some(node_name.into()),
            ..Default::default()
        };
        let rsp: GenericMessage = self.answer(&resolver, &req)?;
        Ok(rsp.to::<AddressResolutionRsp>().map(|rsp| rsp.address))
    }

    fn answer<T: Message>(&self, agent: &AgentID, req: &impl Message) -> Result<T> {
        let timeout = self.request_timeout();
        agent.request(req, timeout)?.ok_or(FjageError::Timeout)
    }
}

impl Drop for UnetSocket {
    fn drop(&mut self) {
        self.close();
    }
}
