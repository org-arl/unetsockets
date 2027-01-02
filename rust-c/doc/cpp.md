# UnetSockets for C++

The library `libunetsocket` and the header `unetsocket.hpp` give C++17 programs the UnetSocket API of UnetStack. This document describes the interface. The `README.md` of the library covers how to build it and link a program with it, and `examples/cpp` holds complete programs.

Everything is in the namespace `unetsocket`.

## Socket

A socket is opened through a node running UnetStack, given by its host name and the TCP port of its API:

```cpp
#include <unetsocket.hpp>

using namespace unetsocket;

UnetSocket sock("localhost", 1101);
```

A third argument gives the options of the gateway that the socket uses. The socket closes when it goes out of scope, or earlier with `close()`. After that, `isClosed()` is true and every call that needs the node throws `GatewayClosedError`. `isClosed()` is also true once the gateway of the socket is closed, or the connection to the node is lost for good.

A socket can be moved but not copied. It may be shared between threads, but only one thread at a time should wait in `receive()`.

## Results and errors

The methods separate an expected outcome from a failure.

An expected outcome is the return value. `receive()` gives an empty optional when no datagram arrives in time, `host()` gives an empty optional for a name that is not known, and `send()` gives false when the node refuses the datagram.

A failure throws `unetsocket::Error` or one of the classes derived from it:

| Exception | Meaning |
| --- | --- |
| `ConnectionFailedError` | The node could not be reached when opening the socket |
| `TimeoutError` | The node did not answer a request in time |
| `GatewayClosedError` | The socket is closed, or was closed during the call |
| `ConnectionLostError` | The connection to the node was lost during the call |
| `ParameterUnavailableError` | The agent does not have the parameter |
| `ProtocolError` | An answer arrived, but not of the type expected |
| `AuthFailureError` | The node denied the call or the credentials |

An argument that is not valid throws `std::invalid_argument`.

## Binding and connecting

`bind(protocol)` makes the socket receive only datagrams of one protocol number. An unbound socket receives the datagrams of every protocol that a socket can carry: `Protocol::DATA`, and the numbers from `Protocol::USER` to `Protocol::MAX`. `bind()` returns false for any other number. `unbind()`, `isBound()` and `getLocalProtocol()` complete the set.

`connect(to, protocol)` sets the destination that `send()` uses. It returns false if the address is negative or the protocol cannot be carried. `disconnect()`, `isConnected()`, `getRemoteAddress()` and `getRemoteProtocol()` complete the set.

`getLocalAddress()` gives the address of the node that the socket is opened through. A getter of an address or of the local protocol returns -1 if there is none. The remote protocol is `Protocol::DATA` until `connect()` sets another.

## Sending

```cpp
sock.send("hello", 31, Protocol::USER);

sock.connect(31, Protocol::USER);
sock.send("hello again");
```

`send(data, to, protocol)` sends a datagram to a node address with a protocol number. `send(data, to)` uses the protocol of the connection, and `send(data)` sends to the connected destination, returning false if the socket is not connected. The data is a `std::string`, a C string, a `std::vector<uint8_t>`, or `Bytes(pointer, length)`.

`send()` returns true once the datagram has gone as far as the send mode asks:

- `UnetSocket::NON_BLOCKING` sends the request to the node and returns.
- `UnetSocket::SEMI_BLOCKING`, the default, waits until the node accepts the datagram. If reliability is set to true, it also waits until the datagram is delivered.
- `UnetSocket::BLOCKING` waits until the datagram is transmitted, or delivered if reliability is asked for.

It returns false if the datagram could not be sent: the address is negative, the socket cannot carry the protocol, no agent provides the datagram service, or the node refused the datagram or failed to deliver it. It throws `TimeoutError` if the node does not answer within the request timeout.

The wait for a datagram to be transmitted or delivered has no time limit. If the connection to the node is lost during that wait, the notification may never arrive, and the call then waits until the socket is closed, even after the gateway reconnects. With the `reconnect` option of the gateway set to false, a lost connection closes the gateway, and `send()` throws instead.

A program that needs a field no attribute sets can build the request itself. `send()` also takes a `DatagramReq` or one of its child classes in the library, such as `TxFrameReq`:

```cpp
DatagramReq req;
req.data = std::vector<uint8_t>{'h', 'e', 'l', 'l', 'o'};
req.to = 31;
req.protocol = Protocol::USER;
sock.send(req);
```

The request is sent as it is, so the attributes of the socket do not apply to it, except the send mode. Its own reliability decides whether a semi-blocking send waits for delivery. A request without a recipient goes to the service provider of the socket. It returns as the other forms do, and false if the message is not a datagram request.

## Receiving

```cpp
sock.bind(Protocol::USER);
sock.setTimeout(10000);
if (std::optional<DatagramNtf> ntf = sock.receive()) {
  std::string text(ntf->data->begin(), ntf->data->end());
  std::cout << text << " from node " << ntf->from << std::endl;
}
```

`receive()` waits for a datagram and returns it as a `DatagramNtf`. The timeout of the socket sets how long it waits: -1, the default, waits until a datagram arrives, 0 does not wait, and any other value is a time in milliseconds. `receive()` gives an empty optional when the time is up.

`cancel()`, called from another thread, makes a waiting `receive()` return an empty optional at once. The cancel travels through the node, so it has no effect while the connection to the node is down.

## Attributes

Each attribute has the methods `get...()` and `set...()`.

| Attribute | Type | Default |
| --- | --- | --- |
| `Timeout` | `int64_t`, milliseconds | -1, wait until a datagram arrives |
| `RequestTimeout` | `int64_t`, milliseconds | 5000 |
| `SendMode` | `int` | `UnetSocket::SEMI_BLOCKING` |
| `Ttl` | `float`, seconds | NaN, no limit |
| `Priority` | `Priority` | `Priority::NORMAL` |
| `Robustness` | `Robustness` | `Robustness::NORMAL` |
| `Reliability` | `std::optional<bool>` | empty, the node decides |
| `Route` | text | not set |
| `MimeType` | text | not set |
| `MessageClass` | text | not set |
| `RemoteRecipient` | text | not set |
| `Mailbox` | text | not set |
| `ServiceProvider` | `std::optional<AgentID>` | chosen by the socket |

A text attribute is a `std::optional<std::string>`.

The request timeout is the longest wait for the node to answer a request of the socket.

If the MIME type, message class, remote recipient or mailbox is set, `send()` sends a remote message instead of a plain datagram. A remote message carries only the protocol `Protocol::DATA`, so `send()` with another protocol returns false.

The service provider is the agent that datagrams are sent to. If none is set, the socket chooses one among the agents that provide the datagram service. `getServiceProvider()` returns the agent in use, or an empty optional if the node has none.

## Lookups

```cpp
std::optional<int32_t> address = sock.host("B");
std::optional<AgentID> phy = sock.agentForService(Services::PHYSICAL);
std::vector<AgentID> all = sock.agentsForService(Services::DATAGRAM);
AgentID link = sock.agent("uwlink");
```

`host()` gives the address of a node by its name. `agent()` gives an agent by its name, and does not check that the agent exists.

## Parameters

An `AgentID` from the socket reads and changes the parameters of the agent:

```cpp
AgentID phy = sock.agent("phy");
std::optional<int32_t> mtu = phy.get<int32_t>("MTU");
std::optional<double> level = phy.get<double>("powerLevel", 1);
phy.set("powerLevel", -10.0, 1);

Map all = phy.getAll();
for (const std::string &name : all.keys()) std::cout << name << std::endl;
```

`get<T>()` is empty only if the parameter has no value, and throws `ParameterUnavailableError` if the agent does not have the parameter. `set()` returns the value that the agent reports after the change. The last argument of each is the index of an indexed parameter. A parameter whose value is a Java enum is read and set as a `std::string`, such as `"UP"`.

## Messages

`unetsocket.hpp` declares a struct for each message class of UnetStack, with the fields of the Java class. A message starts with the defaults of its class, and is sent to an agent with `request()` or `send()`:

```cpp
AgentID bb = sock.agentForService(Services::BASEBAND).value();
RecordBasebandSignalReq req;
req.recLength = 1024;
std::optional<Message> rsp = bb.request<Message>(req, 5000);
if (rsp && rsp->perf == Performative::AGREE) { /* accepted */ }
```

`getGateway()` gives the gateway of the socket, to subscribe to topics and to receive messages other than datagrams:

```cpp
std::optional<RxBasebandSignalNtf> ntf =
    sock.getGateway().receiveReply<RxBasebandSignalNtf>(req, 10000);
```

A field that can be absent in Java is a `std::optional`. A `float` or `double` field is unset when it is NaN. An enum of UnetStack, such as `Priority`, is an `enum class`, with `toString()` and `fromString()` for its Java names.

The classes of the gateway are declared in `fjage.hpp`, which `unetsocket.hpp` includes. The ones used most, such as `AgentID`, `Gateway`, `Message`, `Map`, `Performative` and `FloatArray`, are also in the namespace `unetsocket`.

## Baseband signals

A signal is a `FloatArray`, made from a `std::vector<float>` for a passband signal or a `std::vector<std::complex<float>>` for a baseband signal. `isComplex()` tells which it holds, and `real()` or `complex()` gives the samples.

`setSignal(req, signal, fc)` puts a signal into a `TxBasebandSignalReq`, and checks that the two agree: a complex signal needs a carrier frequency that is not 0, and a real signal needs 0. It throws `std::invalid_argument` if they do not. A baseband signal must have the carrier frequency of the modem, which the baseband agent reports as its parameter `carrierFrequency`.

## Constants

The namespaces `Protocol`, `Services`, `Topics`, `Address` and `MimeType` hold the constants of UnetStack, such as `Protocol::USER`, `Services::DATAGRAM` and `Address::BROADCAST`.
