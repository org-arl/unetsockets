//! Tests against a two-node UnetStack simulation.
//!
//! They run only when the environment variable `UNET_TEST_PORT` gives the API
//! port of node A; node B is expected on the next port. `test/run.sh` starts
//! the simulation and runs them.

use std::sync::{Arc, Mutex, MutexGuard, Once};
use std::thread;
use std::time::{Duration, Instant};
use unetsocket::messages::*;
use unetsocket::*;

static CHANNEL: Mutex<()> = Mutex::new(());
static STARTED: Once = Once::new();

struct Nodes {
    a: UnetSocket,
    b: UnetSocket,
    address_a: i32,
    address_b: i32,
    _channel: MutexGuard<'static, ()>,
}

fn nodes() -> Option<Nodes> {
    let port: u16 =
        std::env::var("UNET_TEST_PORT").ok()?.parse().expect("UNET_TEST_PORT must be a port number");
    let channel = CHANNEL.lock().unwrap_or_else(|poisoned| poisoned.into_inner());
    STARTED.call_once(|| wait_for_simulation(port));
    let a = UnetSocket::new("localhost", port).unwrap();
    let b = UnetSocket::new("localhost", port + 1).unwrap();
    let address_a = a.local_address().unwrap().unwrap();
    let address_b = b.local_address().unwrap().unwrap();
    Some(Nodes { a, b, address_a, address_b, _channel: channel })
}

// The simulation accepts connections a little before its nodes can carry datagrams.
fn wait_for_simulation(port: u16) {
    for _ in 0..12 {
        let a = UnetSocket::new("localhost", port).unwrap();
        let b = UnetSocket::new("localhost", port + 1).unwrap();
        b.bind(Protocol::USER);
        b.set_timeout(5000);
        let sent = match b.local_address() {
            Ok(Some(address)) => a.send_to(b"ready", address, Protocol::USER).unwrap_or(false),
            _ => false,
        };
        if sent && b.receive().unwrap().is_some() {
            return;
        }
        thread::sleep(Duration::from_secs(1));
    }
    panic!("the simulation cannot carry datagrams");
}

fn expect_datagram(sock: &UnetSocket, from: i32, data: &[u8]) -> DatagramNtf {
    sock.set_timeout(10_000);
    let ntf = sock.receive().unwrap().expect("no datagram arrived");
    assert_eq!(ntf.from, from);
    assert_eq!(ntf.data.as_deref(), Some(data));
    ntf
}

#[test]
fn opens_and_closes() {
    let Some(n) = nodes() else { return };
    assert!(!n.a.is_closed());
    n.a.close();
    assert!(n.a.is_closed());
    n.a.close();
    assert!(matches!(n.a.send_to(b"x", n.address_b, Protocol::USER), Err(Error::GatewayClosed)));
    assert!(matches!(n.a.receive(), Err(Error::GatewayClosed)));
    assert!(matches!(n.a.host("B"), Err(Error::GatewayClosed)));
}

#[test]
fn closes_with_its_gateway() {
    let Some(n) = nodes() else { return };
    n.a.gateway().close();
    assert!(n.a.is_closed());
    assert!(matches!(n.a.receive(), Err(Error::GatewayClosed)));
}

#[test]
fn reports_a_node_that_cannot_be_reached() {
    if std::env::var("UNET_TEST_PORT").is_err() {
        return;
    }
    assert!(matches!(UnetSocket::new("localhost", 1), Err(Error::ConnectionFailed(_))));
}

#[test]
fn binds_and_unbinds() {
    let Some(n) = nodes() else { return };
    assert!(!n.a.is_bound());
    assert_eq!(n.a.local_protocol(), None);
    assert!(n.a.bind(Protocol::USER));
    assert!(n.a.is_bound());
    assert_eq!(n.a.local_protocol(), Some(Protocol::USER));
    assert!(n.a.bind(Protocol::DATA));
    assert_eq!(n.a.local_protocol(), Some(Protocol::DATA));
    assert!(!n.a.bind(Protocol::DATA + 1));
    assert!(!n.a.bind(Protocol::MAX + 1));
    assert_eq!(n.a.local_protocol(), Some(Protocol::DATA));
    n.a.unbind();
    assert!(!n.a.is_bound());
}

#[test]
fn connects_and_disconnects() {
    let Some(n) = nodes() else { return };
    assert!(!n.a.is_connected());
    assert_eq!(n.a.remote_address(), None);
    assert_eq!(n.a.remote_protocol(), Protocol::DATA);
    assert!(n.a.connect(n.address_b, Protocol::USER));
    assert!(n.a.is_connected());
    assert_eq!(n.a.remote_address(), Some(n.address_b));
    assert_eq!(n.a.remote_protocol(), Protocol::USER);
    assert!(!n.a.connect(-1, Protocol::USER));
    assert!(!n.a.connect(n.address_b, Protocol::USER - 1));
    assert_eq!(n.a.remote_address(), Some(n.address_b));
    n.a.disconnect();
    assert!(!n.a.is_connected());
    assert_eq!(n.a.remote_protocol(), Protocol::DATA);
}

#[test]
fn keeps_attributes() {
    let Some(n) = nodes() else { return };
    let s = &n.a;
    assert_eq!(s.timeout(), -1);
    s.set_timeout(250);
    assert_eq!(s.timeout(), 250);
    assert_eq!(s.request_timeout(), 5000);
    s.set_request_timeout(1000);
    assert_eq!(s.request_timeout(), 1000);
    assert_eq!(s.send_mode(), SendMode::SemiBlocking);
    s.set_send_mode(SendMode::Blocking);
    assert_eq!(s.send_mode(), SendMode::Blocking);
    assert_eq!(s.ttl(), None);
    s.set_ttl(Some(30.0));
    assert_eq!(s.ttl(), Some(30.0));
    assert_eq!(s.priority(), Priority::Normal);
    s.set_priority(Priority::High);
    assert_eq!(s.priority(), Priority::High);
    assert_eq!(s.robustness(), Robustness::Normal);
    s.set_robustness(Robustness::Robust);
    assert_eq!(s.robustness(), Robustness::Robust);
    assert_eq!(s.reliability(), None);
    s.set_reliability(Some(false));
    assert_eq!(s.reliability(), Some(false));
    assert_eq!(s.route(), None);
    s.set_route(Some("r1"));
    assert_eq!(s.route().as_deref(), Some("r1"));
    assert_eq!(s.mime_type(), None);
    s.set_mime_type(Some(MimeType::TEXT));
    assert_eq!(s.mime_type().as_deref(), Some(MimeType::TEXT));
    assert_eq!(s.message_class(), None);
    s.set_message_class(Some("org.example.Msg"));
    assert_eq!(s.message_class().as_deref(), Some("org.example.Msg"));
    assert_eq!(s.remote_recipient(), None);
    s.set_remote_recipient(Some("shell"));
    assert_eq!(s.remote_recipient().as_deref(), Some("shell"));
    assert_eq!(s.mailbox(), None);
    s.set_mailbox(Some("box"));
    assert_eq!(s.mailbox().as_deref(), Some("box"));
    s.set_mailbox(None);
    assert_eq!(s.mailbox(), None);
    let phy = s.agent("phy");
    s.set_service_provider(Some(phy.clone()));
    assert_eq!(s.service_provider().unwrap(), Some(phy));
    s.set_service_provider(None);
    assert_ne!(s.service_provider().unwrap(), None);
}

#[test]
fn looks_up_nodes_and_agents() {
    let Some(n) = nodes() else { return };
    assert_ne!(n.address_a, n.address_b);
    assert_eq!(n.a.host("B").unwrap(), Some(n.address_b));
    assert_eq!(n.b.host("A").unwrap(), Some(n.address_a));
    let phy = n.a.agent_for_service(Services::PHYSICAL).unwrap().unwrap();
    assert_eq!(phy.name(), "phy");
    assert_eq!(n.a.agent_for_service("org.example.NoSuchService").unwrap(), None);
    let providers = n.a.agents_for_service(Services::DATAGRAM).unwrap();
    assert!(providers.len() > 1);
    assert!(providers.contains(&phy));
    assert!(n.a.agents_for_service("org.example.NoSuchService").unwrap().is_empty());
    assert_eq!(n.a.agent("phy"), phy);
    assert!(std::ptr::eq(n.a.gateway(), n.a.gateway()));
}

#[test]
fn refuses_what_cannot_be_sent() {
    let Some(n) = nodes() else { return };
    assert!(!n.a.send(b"x").unwrap());
    assert!(!n.a.send_to(b"x", -1, Protocol::USER).unwrap());
    assert!(!n.a.send_to(b"x", n.address_b, Protocol::USER - 1).unwrap());
    assert!(!n.a.send_to(b"x", n.address_b, Protocol::MAX + 1).unwrap());
    n.a.set_mailbox(Some("box"));
    assert!(!n.a.send_to(b"x", n.address_b, Protocol::USER).unwrap());
    n.a.set_mailbox(None);
    let too_long = vec![0u8; 100_000];
    n.a.set_service_provider(Some(n.a.agent("phy")));
    assert!(!n.a.send_to(&too_long, n.address_b, Protocol::USER).unwrap());
}

#[test]
fn reports_an_agent_that_does_not_answer() {
    let Some(n) = nodes() else { return };
    n.a.set_request_timeout(500);
    n.a.set_service_provider(Some(n.a.agent("no-such-agent")));
    let start = Instant::now();
    assert!(matches!(n.a.send_to(b"x", n.address_b, Protocol::USER), Err(Error::Timeout)));
    assert!(start.elapsed() < Duration::from_secs(3));
}

#[test]
fn sends_and_receives() {
    let Some(n) = nodes() else { return };
    assert!(n.b.bind(Protocol::USER));
    assert!(n.a.send_to(b"to an address", n.address_b, Protocol::USER).unwrap());
    let ntf = expect_datagram(&n.b, n.address_a, b"to an address");
    assert_eq!(ntf.to, n.address_b);
    assert_eq!(ntf.protocol, Protocol::USER);

    assert!(n.a.connect(n.address_b, Protocol::USER));
    assert!(n.a.send(b"connected").unwrap());
    expect_datagram(&n.b, n.address_a, b"connected");
}

#[test]
fn receives_only_the_bound_protocol() {
    let Some(n) = nodes() else { return };
    assert!(n.b.bind(Protocol::USER + 1));
    assert!(n.a.send_to(b"other", n.address_b, Protocol::USER).unwrap());
    assert!(n.a.send_to(b"bound", n.address_b, Protocol::USER + 1).unwrap());
    expect_datagram(&n.b, n.address_a, b"bound");
    n.b.set_timeout(0);
    assert!(n.b.receive().unwrap().is_none());
}

#[test]
fn receives_any_protocol_when_unbound() {
    let Some(n) = nodes() else { return };
    assert!(n.a.send_to(b"data", n.address_b, Protocol::DATA).unwrap());
    assert_eq!(expect_datagram(&n.b, n.address_a, b"data").protocol, Protocol::DATA);
    assert!(n.a.send_to(b"user", n.address_b, Protocol::USER + 2).unwrap());
    assert_eq!(expect_datagram(&n.b, n.address_a, b"user").protocol, Protocol::USER + 2);
}

#[test]
fn stops_waiting_at_the_timeout() {
    let Some(n) = nodes() else { return };
    n.a.bind(Protocol::USER);
    n.a.set_timeout(0);
    let start = Instant::now();
    assert!(n.a.receive().unwrap().is_none());
    assert!(start.elapsed() < Duration::from_millis(300));
    n.a.set_timeout(500);
    let start = Instant::now();
    assert!(n.a.receive().unwrap().is_none());
    assert!(start.elapsed() >= Duration::from_millis(450));
    assert!(start.elapsed() < Duration::from_secs(3));
}

#[test]
fn receives_a_waiting_datagram_without_a_timeout() {
    let Some(n) = nodes() else { return };
    assert!(n.a.bind(Protocol::USER));
    assert!(n.b.send_to(b"other", n.address_a, Protocol::USER + 1).unwrap());
    assert!(n.b.send_to(b"wanted", n.address_a, Protocol::USER).unwrap());
    thread::sleep(Duration::from_secs(8));
    n.a.set_timeout(0);
    let ntf = n.a.receive().unwrap().expect("no datagram was waiting");
    assert_eq!(ntf.data.as_deref(), Some(&b"wanted"[..]));
    assert!(n.a.receive().unwrap().is_none());
}

#[test]
fn ignores_a_cancel_that_arrives_late() {
    let Some(n) = nodes() else { return };
    assert!(n.a.bind(Protocol::USER));
    let late = DatagramNtf { protocol: -1, ..Default::default() };
    assert!(n.a.gateway().agent_id().send(&late));
    thread::sleep(Duration::from_millis(500));
    assert!(n.b.send_to(b"after", n.address_a, Protocol::USER).unwrap());
    expect_datagram(&n.a, n.address_b, b"after");
}

#[test]
fn cancels_a_receive() {
    let Some(n) = nodes() else { return };
    let sock = Arc::new(n.a);
    sock.cancel();
    let waiting = Arc::clone(&sock);
    let receiver = thread::spawn(move || {
        let start = Instant::now();
        (waiting.receive().unwrap().is_none(), start.elapsed())
    });
    thread::sleep(Duration::from_millis(500));
    sock.cancel();
    let (nothing, waited) = receiver.join().unwrap();
    assert!(nothing);
    assert!(waited >= Duration::from_millis(400));
    assert!(waited < Duration::from_secs(5));
    sock.set_timeout(0);
    assert!(sock.receive().unwrap().is_none());
}

#[test]
fn sends_in_each_mode() {
    let Some(n) = nodes() else { return };
    assert!(n.b.bind(Protocol::USER));
    let mut waited = Vec::new();
    for mode in [SendMode::NonBlocking, SendMode::SemiBlocking, SendMode::Blocking] {
        n.a.set_send_mode(mode);
        let start = Instant::now();
        assert!(n.a.send_to(b"sent", n.address_b, Protocol::USER).unwrap());
        waited.push(start.elapsed());
        expect_datagram(&n.b, n.address_a, b"sent");
    }
    assert!(waited[2] >= Duration::from_millis(300));
    assert!(waited[2] > waited[1]);

    n.a.set_request_timeout(500);
    n.a.set_service_provider(Some(n.a.agent("nobody")));
    n.a.set_send_mode(SendMode::NonBlocking);
    assert!(n.a.send_to(b"unanswered", n.address_b, Protocol::USER).unwrap());
    n.a.set_send_mode(SendMode::SemiBlocking);
    assert!(matches!(n.a.send_to(b"unanswered", n.address_b, Protocol::USER), Err(Error::Timeout)));
}

#[test]
fn sends_through_its_own_node() {
    let Some(n) = nodes() else { return };
    assert!(n.b.bind(Protocol::USER));
    let provider = n.b.agent_for_service(Services::LINK).unwrap().unwrap();
    n.a.set_service_provider(Some(provider));
    assert!(n.a.send_to(b"own node", n.address_b, Protocol::USER).unwrap());
    expect_datagram(&n.b, n.address_a, b"own node");
}

#[test]
fn waits_for_a_frame_that_the_modem_transmits() {
    let Some(n) = nodes() else { return };
    assert!(n.b.bind(Protocol::USER));
    n.a.set_service_provider(n.a.agent_for_service(Services::PHYSICAL).unwrap());
    n.a.set_send_mode(SendMode::Blocking);
    assert!(n.a.send_to(b"frame", n.address_b, Protocol::USER).unwrap());
    expect_datagram(&n.b, n.address_a, b"frame");
}

#[test]
fn sends_a_request_that_the_caller_builds() {
    let Some(n) = nodes() else { return };
    assert!(n.b.bind(Protocol::USER));
    let datagram = DatagramReq {
        data: Some(b"built".to_vec()),
        to: n.address_b,
        protocol: Protocol::USER,
        ..Default::default()
    };
    assert!(n.a.send_request(&datagram).unwrap());
    expect_datagram(&n.b, n.address_a, b"built");

    let mut frame = TxFrameReq {
        data: Some(b"frame".to_vec()),
        to: n.address_b,
        protocol: Protocol::USER,
        ..Default::default()
    };
    frame.recipient = n.a.agent_for_service(Services::PHYSICAL).unwrap();
    n.a.set_service_provider(Some(n.a.agent("nobody")));
    n.a.set_send_mode(SendMode::Blocking);
    assert!(n.a.send_request(&frame).unwrap());
    expect_datagram(&n.b, n.address_a, b"frame");

    let nobody = (1..).find(|address| ![n.address_a, n.address_b].contains(address)).unwrap();
    let lost = |reliability| DatagramReq { to: nobody, protocol: Protocol::USER, reliability, ..Default::default() };
    n.a.set_service_provider(None);
    n.a.set_send_mode(SendMode::SemiBlocking);
    assert!(n.a.send_request(&lost(None)).unwrap());
    assert!(!n.a.send_request(&lost(Some(true))).unwrap());

    let reserved = DatagramReq { to: n.address_b, protocol: Protocol::USER - 1, ..Default::default() };
    assert!(!n.a.send_request(&reserved).unwrap());
    assert!(!n.a.send_request(&AddressResolutionReq::default()).unwrap());
}

#[test]
fn delivers_reliably() {
    let Some(n) = nodes() else { return };
    assert!(n.b.bind(Protocol::USER));
    n.a.set_reliability(Some(true));
    assert!(n.a.send_to(b"reliable", n.address_b, Protocol::USER).unwrap());
    expect_datagram(&n.b, n.address_a, b"reliable");
    let nobody = (1..).find(|address| ![n.address_a, n.address_b].contains(address)).unwrap();
    assert!(!n.a.send_to(b"lost", nobody, Protocol::USER).unwrap());
}

#[test]
fn sends_a_remote_message() {
    let Some(n) = nodes() else { return };
    let remote = n.b.agent_for_service(Services::REMOTE).unwrap().unwrap();
    n.b.gateway().subscribe(&remote);
    n.a.set_mime_type(Some(MimeType::TEXT));
    assert!(n.a.send_to(b"remote", n.address_b, Protocol::DATA).unwrap());
    let ntf = n.b.gateway().receive_by_type::<RemoteMessageNtf>(10_000u64).unwrap().expect("no remote message");
    assert_eq!(ntf.data.as_deref(), Some(&b"remote"[..]));
    assert_eq!(ntf.mime_type, MimeType::TEXT);
    assert_eq!(ntf.from, n.address_a);
}

#[test]
fn reads_and_sets_parameters() {
    let Some(n) = nodes() else { return };
    let phy = n.a.agent("phy");
    assert!(phy.get::<i32>("MTU").unwrap() > 0);
    assert!(phy.get_all().unwrap().len() > 5);
    let before: f64 = phy.get_indexed("powerLevel", 1).unwrap();
    let after = phy.set_indexed("powerLevel", 1, before - 1.0).unwrap();
    assert_eq!(after, Value::Float(before - 1.0));
    assert_eq!(phy.get_indexed::<f64>("powerLevel", 1).unwrap(), before - 1.0);
    phy.set_indexed("powerLevel", 1, before).unwrap();
    assert!(matches!(phy.get::<i32>("noSuchParameter"), Err(Error::ParameterUnavailable(_))));
}

#[test]
fn reads_and_sets_an_enum_parameter() {
    let Some(n) = nodes() else { return };
    let link = n.a.agent("uwlink");
    let status: String = link.get_indexed("status", n.address_b).unwrap();
    assert!(["UP", "DOWN", "UNKNOWN"].contains(&status.as_str()));
    let set = link.set_indexed("status", n.address_b, "DOWN").unwrap();
    assert_eq!(set, Value::String("DOWN".into()));
    assert_eq!(link.get_indexed::<String>("status", n.address_b).unwrap(), "DOWN");
    link.set_indexed("status", n.address_b, "UP").unwrap();
    assert_eq!(link.get_indexed::<String>("status", n.address_b).unwrap(), "UP");
}

#[test]
fn transmits_and_records_signals() {
    let Some(n) = nodes() else { return };
    let bb = n.a.agent_for_service(Services::BASEBAND).unwrap().unwrap();
    let bb_b = n.b.agent_for_service(Services::BASEBAND).unwrap().unwrap();
    n.b.gateway().subscribe(&bb_b);
    let fc: f32 = bb.get("carrierFrequency").unwrap();
    let samples: Vec<Complex<f32>> =
        (0..1000).map(|i| Complex::new((i as f32 * 0.1).cos(), (i as f32 * 0.1).sin())).collect();
    let req = TxBasebandSignalReq::with_signal(FloatArray::Complex(samples.clone()), fc).unwrap();
    let rsp: GenericMessage = bb.request(&req, 5000u64).unwrap().expect("no answer");
    assert_eq!(rsp.perf, Some(Performative::Agree));
    let ntf = n.b.gateway().receive_by_type::<RxBasebandSignalNtf>(10_000u64).unwrap().expect("no signal");
    assert_eq!(ntf.fc, fc);
    assert!(matches!(ntf.signal, Some(FloatArray::Complex(received)) if received.len() >= samples.len()));

    let req = RecordBasebandSignalReq { rec_length: Some(256), ..Default::default() };
    let rsp: GenericMessage = bb.request(&req, 5000u64).unwrap().expect("no answer");
    assert_eq!(rsp.perf, Some(Performative::Agree));
    let ntf: RxBasebandSignalNtf =
        n.a.gateway().receive_reply(&req.message_id, 10_000u64).unwrap().expect("no recording");
    assert!(matches!(ntf.signal, Some(FloatArray::Complex(recorded)) if recorded.len() == 256));
}
