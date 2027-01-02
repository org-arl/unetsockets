# UnetSockets for Rust

The crate `unetsocket` gives Rust programs the UnetSocket API of UnetStack. This document describes its interface. The `README.md` of the library covers how to add the crate to a project, and `examples/rust` holds complete programs.

## Socket

A socket is opened through a node running UnetStack, given by its host name and the TCP port of its API:

```rust
use unetsocket::{Protocol, UnetSocket};

let sock = UnetSocket::new("localhost", 1101)?;
```

`UnetSocket::with_options()` also takes the options of the gateway that the socket uses, such as whether to reconnect when the connection is lost. The socket closes when it is dropped, or earlier with `close()`. After that, `is_closed()` is true and every call that needs the node fails with `Error::GatewayClosed`. `is_closed()` is also true once the gateway of the socket is closed, or the connection to the node is lost for good.

All the methods take `&self`, so a socket can be shared between threads, for example in an `Arc`. Only one thread at a time should wait in `receive()`.

## Results and errors

The methods separate an expected outcome from a failure.

An expected outcome is part of the return value. `receive()` gives `Ok(None)` when no datagram arrives in time, `host()` gives `Ok(None)` for a name that is not known, and `send()` gives `Ok(false)` when the node refuses the datagram.

A failure is an `Err` with an `unetsocket::Error`. The ones a program is likely to meet are:

| Error | Meaning |
| --- | --- |
| `ConnectionFailed` | The node could not be reached when opening the socket |
| `Timeout` | The node did not answer a request in time |
| `GatewayClosed` | The socket is closed, or was closed during the call |
| `ParameterUnavailable` | The agent does not have the parameter |
| `AuthFailure` | The node denied the call or the credentials |

`unetsocket::Result<T>` is a `Result` with this error type.

## Binding and connecting

`bind(protocol)` makes the socket receive only datagrams of one protocol number. An unbound socket receives the datagrams of every protocol that a socket can carry: `Protocol::DATA`, and the numbers from `Protocol::USER` to `Protocol::MAX`. `bind()` returns false for any other number. `unbind()`, `is_bound()` and `local_protocol()` complete the set.

`connect(to, protocol)` sets the destination that `send()` uses. It returns false if the address is negative or the protocol cannot be carried. `disconnect()`, `is_connected()`, `remote_address()` and `remote_protocol()` complete the set.

`local_address()` gives the address of the node that the socket is opened through, or `None` if the node does not report one.

## Sending

```rust
sock.send_to(b"hello", 31, Protocol::USER)?;

sock.connect(31, Protocol::USER);
sock.send(b"hello again")?;
```

`send_to(data, to, protocol)` sends a datagram to a node address with a protocol number. `send(data)` sends to the connected destination, and returns `Ok(false)` if the socket is not connected.

Each returns `Ok(true)` once the datagram has gone as far as the send mode asks:

- `SendMode::NonBlocking` sends the request to the node and returns.
- `SendMode::SemiBlocking`, the default, waits until the node accepts the datagram. If reliability is set to true, it also waits until the datagram is delivered.
- `SendMode::Blocking` waits until the datagram is transmitted, or delivered if reliability is asked for.

Each returns `Ok(false)` if the datagram could not be sent: the address is negative, the socket cannot carry the protocol, no agent provides the datagram service, or the node refused the datagram or failed to deliver it. Each fails with `Error::Timeout` if the node does not answer within the request timeout.

The wait for a datagram to be transmitted or delivered has no time limit. If the connection to the node is lost during that wait, the notification may never arrive, and the call then waits until the socket is closed, even after the gateway reconnects. With the `reconnect` option of the gateway set to false, a lost connection closes the gateway, and the call fails instead.

A program that needs a field no attribute sets can build the request itself. `send_request()` takes a `DatagramReq` or one of its child classes in the library, such as `TxFrameReq`:

```rust
let req = DatagramReq {
    data: Some(b"hello".to_vec()),
    to: 31,
    protocol: Protocol::USER,
    ..Default::default()
};
sock.send_request(&req)?;
```

The request is sent as it is, so the attributes of the socket do not apply to it, except the send mode. Its own reliability decides whether a semi-blocking send waits for delivery. A request without a recipient goes to the service provider of the socket. It returns as `send_to()` does, and `Ok(false)` if the message is not a datagram request.

## Receiving

```rust
sock.bind(Protocol::USER);
sock.set_timeout(10_000);
if let Some(ntf) = sock.receive()? {
    println!("{:?} from node {}", ntf.data, ntf.from);
}
```

`receive()` waits for a datagram and returns it as a `DatagramNtf`. The timeout of the socket sets how long it waits: -1, the default, waits until a datagram arrives, 0 does not wait, and any other value is a time in milliseconds. `receive()` gives `Ok(None)` when the time is up.

`cancel()`, called from another thread, makes a waiting `receive()` return `Ok(None)` at once. The cancel travels through the node, so it has no effect while the connection to the node is down.

## Attributes

Each attribute has a getter of its name and a setter with the prefix `set_`.

| Attribute | Type | Default |
| --- | --- | --- |
| `timeout` | `i64`, milliseconds | -1, wait until a datagram arrives |
| `request_timeout` | `u64`, milliseconds | 5000 |
| `send_mode` | `SendMode` | `SemiBlocking` |
| `ttl` | `Option<f32>`, seconds | `None`, no limit |
| `priority` | `Priority` | `Normal` |
| `robustness` | `Robustness` | `Normal` |
| `reliability` | `Option<bool>` | `None`, the node decides |
| `route` | text | not set |
| `mime_type` | text | not set |
| `message_class` | text | not set |
| `remote_recipient` | text | not set |
| `mailbox` | text | not set |
| `service_provider` | `AgentID` | chosen by the socket |

The getter of a text attribute returns `Option<String>`, and its setter takes `Option<&str>`.

The request timeout is the longest wait for the node to answer a request of the socket.

If the MIME type, message class, remote recipient or mailbox is set, `send()` sends a remote message instead of a plain datagram. A remote message carries only the protocol `Protocol::DATA`, so `send_to()` with another protocol returns `Ok(false)`.

The service provider is the agent that datagrams are sent to. If none is set, the socket chooses one among the agents that provide the datagram service. `service_provider()` returns the agent in use, or `Ok(None)` if the node has none.

## Lookups

```rust
let address = sock.host("B")?;                                 // Option<i32>
let phy = sock.agent_for_service(Services::PHYSICAL)?;          // Option<AgentID>
let all = sock.agents_for_service(Services::DATAGRAM)?;         // Vec<AgentID>
let link = sock.agent("uwlink");                                // AgentID
```

`host()` gives the address of a node by its name. `agent()` gives an agent by its name, and does not check that the agent exists.

## Parameters

An `AgentID` from the socket reads and changes the parameters of the agent:

```rust
let phy = sock.agent("phy");
let mtu: i32 = phy.get("MTU")?;
let level: f64 = phy.get_indexed("powerLevel", 1)?;
phy.set_indexed("powerLevel", 1, -10.0)?;
for (name, value) in phy.get_all()?.into_map() {
    println!("{name} = {value:?}");
}
```

`get()` converts the value to the type asked for, which can be `Value` to accept any type. An indexed parameter has no value at an index that does not exist: asking for an `Option`, such as `Option<f64>`, then gives `None`, and asking for a plain type fails. `set()` returns the value that the agent reports after the change. A parameter whose value is a Java enum is read and set as text, such as `"UP"`.

## Messages

The module `unetsocket::messages` holds a struct for each message class of UnetStack, with the fields of the Java class in snake case. A message is made with the defaults of its class, and sent to an agent with `request()` or `send()`:

```rust
use unetsocket::messages::*;
use unetsocket::*;

let bb = sock.agent_for_service(Services::BASEBAND)?.expect("no baseband service");
let req = RecordBasebandSignalReq { rec_length: Some(1024), ..Default::default() };
let rsp: Option<GenericMessage> = bb.request(&req, 5000u64)?;
```

`sock.gateway()` gives the gateway of the socket, to subscribe to topics and to receive messages other than datagrams:

```rust
let ntf: Option<RxBasebandSignalNtf> = sock.gateway().receive_reply(&req.message_id, 10_000u64)?;
```

A field that can be absent in Java is an `Option`. A `f32` or `f64` field is unset when it is NaN. An enum of UnetStack, such as `Priority`, is a Rust enum.

## Baseband signals

A signal is a `FloatArray`, which is either `FloatArray::Real` for a passband signal or `FloatArray::Complex` for a baseband signal.

`TxBasebandSignalReq::with_signal(signal, fc)` makes a request to transmit a signal, and checks that the two agree: a complex signal needs a carrier frequency that is not 0, and a real signal needs 0. A baseband signal must have the carrier frequency of the modem, which the baseband agent reports as its parameter `carrierFrequency`.

## Constants

`Protocol`, `Services`, `Topics`, `Address` and `MimeType` hold the constants of UnetStack, such as `Protocol::USER`, `Services::DATAGRAM` and `Address::BROADCAST`.
