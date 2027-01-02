# UnetSockets for C

The library `libunetsocket` and the header `unetsocket.h` give C programs the UnetSocket API of UnetStack. This document describes the interface. The `README.md` of the library covers how to build it and link a program with it, and `examples/c` holds complete programs.

## Socket

A socket is opened through a node running UnetStack, given by its host name and the TCP port of its API:

```c
#include <unetsocket.h>

int err;
UnetSocket *sock = new_UnetSocket("localhost", 1101, NULL, &err);
```

The third argument is the options of the gateway that the socket uses, or `NULL` for the defaults. `new_UnetSocket()` returns `NULL` if the node cannot be reached.

`unet_free(sock)` closes the socket and releases it. `UnetSocket_close()` only closes it: calls on a closed socket are safe, and those that need the node fail with `UNET_ERR_CLOSED`. `UnetSocket_isClosed()` is also true once the gateway of the socket is closed, or the connection to the node is lost for good.

A socket may be shared between threads. Only one thread at a time should wait in `UnetSocket_receive()`.

## Results and errors

The functions separate an expected outcome from a failure.

An expected outcome is the return value. `UnetSocket_receive()` returns `NULL` when no datagram arrives in time, `UnetSocket_host()` returns -1 for a name that is not known, and `UnetSocket_send()` returns false when the node refuses the datagram.

A failure is reported through the last argument, `int *err`, which may be `NULL`. The function stores `UNET_OK` there, or one of these codes:

| Code | Meaning |
| --- | --- |
| `UNET_ERR_CONNECTION_FAILED` | The node could not be reached when opening the socket |
| `UNET_ERR_TIMEOUT` | The node did not answer a request in time |
| `UNET_ERR_CLOSED` | The socket is closed, or was closed during the call |
| `UNET_ERR_CONNECTION_LOST` | The connection to the node was lost during the call |
| `UNET_ERR_PARAM_UNAVAILABLE` | The agent does not have the parameter |
| `UNET_ERR_PROTOCOL` | An answer arrived, but not of the type expected |
| `UNET_ERR_INVALID_ARGUMENT` | An argument is not valid |
| `UNET_ERR_AUTH_FAILURE` | The node denied the call or the credentials |

## Ownership

Whatever the library returns as a pointer is released by the caller with `unet_free()`: a socket, a received message, an agent ID, a text. The exceptions are results that belong to something else, and are valid until that is released:

- The gateway from `UnetSocket_getGateway()` belongs to the socket, and the agent ID from `Gateway_getAgentID()` belongs to the gateway.
- The name from `AgentID_getName()` belongs to the agent ID.
- A key, text, array or map read from a map, as with `Map_key()`, `Map_getString()` or `Map_getFloats()`, belongs to the map.
- The class name and the fields read from a message with `Message_getClassName()` and `Message_fields()` belong to the message.

`fjage.h` says so at each such function.

A message made with one of the `new_...()` macros lives in the block where it is made, and is not released.

## Binding and connecting

`UnetSocket_bind(sock, protocol)` makes the socket receive only datagrams of one protocol number. An unbound socket receives the datagrams of every protocol that a socket can carry: `Protocol_DATA`, and the numbers from `Protocol_USER` to `Protocol_MAX`. It returns false for any other number. `UnetSocket_unbind()`, `UnetSocket_isBound()` and `UnetSocket_getLocalProtocol()` complete the set.

`UnetSocket_connect(sock, to, protocol)` sets the destination that `UnetSocket_send()` uses. It returns false if the address is negative or the protocol cannot be carried. `UnetSocket_disconnect()`, `UnetSocket_isConnected()`, `UnetSocket_getRemoteAddress()` and `UnetSocket_getRemoteProtocol()` complete the set.

`UnetSocket_getLocalAddress(sock, &err)` gives the address of the node that the socket is opened through. A getter of an address or of the local protocol returns -1 if there is none. The remote protocol is `Protocol_DATA` until `UnetSocket_connect()` sets another.

## Sending

```c
const char *text = "hello";
UnetSocket_sendTo(sock, (const uint8_t *)text, strlen(text), 31, Protocol_USER, &err);

UnetSocket_connect(sock, 31, Protocol_USER);
UnetSocket_send(sock, (const uint8_t *)text, strlen(text), &err);
```

`UnetSocket_sendTo()` sends a datagram to a node address with a protocol number. `UnetSocket_send()` sends to the connected destination, and returns false if the socket is not connected.

Each returns true once the datagram has gone as far as the send mode asks:

- `UnetSocket_NON_BLOCKING` sends the request to the node and returns.
- `UnetSocket_SEMI_BLOCKING`, the default, waits until the node accepts the datagram. If reliability is set to true, it also waits until the datagram is delivered.
- `UnetSocket_BLOCKING` waits until the datagram is transmitted, or delivered if reliability is asked for.

Each returns false with `UNET_OK` if the datagram could not be sent: the address is negative, the socket cannot carry the protocol, no agent provides the datagram service, or the node refused the datagram or failed to deliver it. Each fails with `UNET_ERR_TIMEOUT` if the node does not answer within the request timeout.

The data may be `NULL` only if the length is 0, which sends an empty datagram. `NULL` with any other length fails with `UNET_ERR_INVALID_ARGUMENT`.

The wait for a datagram to be transmitted or delivered has no time limit. If the connection to the node is lost during that wait, the notification may never arrive, and the call then waits until the socket is closed, even after the gateway reconnects. With the `reconnect` option of the gateway set to false, a lost connection closes the gateway, and the call fails instead.

A program that needs a field no attribute sets can build the request itself. `UnetSocket_sendRequest()` takes a `DatagramReq` or one of its child classes in the library, such as a `TxFrameReq`:

```c
DatagramReq *req = new_DatagramReq(.data = Bytes((const uint8_t *)text, strlen(text)), .to = 31,
                                   .protocol = Protocol_USER);
UnetSocket_sendRequest(sock, req, &err);
```

The request is sent as it is, so the attributes of the socket do not apply to it, except the send mode. Its own reliability decides whether a semi-blocking send waits for delivery. A request without a recipient goes to the service provider of the socket. If the request has no message ID, it is given one. The function returns as `UnetSocket_sendTo()` does, and false if the message is not a datagram request.

## Receiving

```c
UnetSocket_bind(sock, Protocol_USER);
UnetSocket_setTimeout(sock, 10000);
DatagramNtf *ntf = UnetSocket_receive(sock, &err);
if (ntf != NULL) {
  printf("%zu bytes from node %d\n", ntf->data.length, ntf->from);
  unet_free(ntf);
}
```

`UnetSocket_receive()` waits for a datagram and returns it as a `DatagramNtf`. The timeout of the socket sets how long it waits: -1, the default, waits until a datagram arrives, 0 does not wait, and any other value is a time in milliseconds. It returns `NULL` with `UNET_OK` when the time is up.

`UnetSocket_cancel()`, called from another thread, makes a waiting `UnetSocket_receive()` return `NULL` at once. The cancel travels through the node, so it has no effect while the connection to the node is down.

## Attributes

Each attribute has the functions `UnetSocket_get...()` and `UnetSocket_set...()`.

| Attribute | Type | Default |
| --- | --- | --- |
| `Timeout` | `int64_t`, milliseconds | -1, wait until a datagram arrives |
| `RequestTimeout` | `int64_t`, milliseconds | 5000 |
| `SendMode` | `int` | `UnetSocket_SEMI_BLOCKING` |
| `Ttl` | `float`, seconds | `NAN`, no limit |
| `Priority` | `int`, a `Priority` | `Priority_NORMAL` |
| `Robustness` | `int`, a `Robustness` | `Robustness_NORMAL` |
| `Reliability` | `MaybeBool` | unset, the node decides |
| `Route` | text | `NULL` |
| `MimeType` | text | `NULL` |
| `MessageClass` | text | `NULL` |
| `RemoteRecipient` | text | `NULL` |
| `Mailbox` | text | `NULL` |
| `ServiceProvider` | `AgentID *` | chosen by the socket |

Reliability is set with `SomeBool(true)`, `SomeBool(false)` or `UnsetBool()`. The getter of a text attribute returns a copy to release with `unet_free()`, or `NULL`.

The request timeout is the longest wait for the node to answer a request of the socket.

If the MIME type, message class, remote recipient or mailbox is set, `UnetSocket_send()` sends a remote message instead of a plain datagram. A remote message carries only the protocol `Protocol_DATA`, so `UnetSocket_sendTo()` with another protocol returns false.

The service provider is the agent that datagrams are sent to. If none is set, the socket chooses one among the agents that provide the datagram service. `UnetSocket_getServiceProvider()` returns the agent in use, or `NULL` with `UNET_OK` if the node has none.

## Lookups

```c
int32_t address = UnetSocket_host(sock, "B", &err);
AgentID *phy = UnetSocket_agentForService(sock, Services_PHYSICAL, &err);
size_t count = 0;
AgentID **all = UnetSocket_agentsForService(sock, Services_DATAGRAM, &count, &err);
AgentID *link = UnetSocket_agent(sock, "uwlink");
```

`UnetSocket_host()` gives the address of a node by its name, or -1. `UnetSocket_agent()` gives an agent by its name, and does not check that the agent exists. One `unet_free()` of the array from `UnetSocket_agentsForService()` releases the array and its agent IDs.

## Parameters

An `AgentID` from the socket reads and changes the parameters of the agent. There is one getter and one setter for each type. Each has a plain form, such as `AgentID_getInt()`, and a form for an indexed parameter, such as `AgentID_getIndexedInt()`, which takes the index after the name:

```c
AgentID *phy = UnetSocket_agent(sock, "phy");
int32_t mtu = 0;
AgentID_getInt(phy, "MTU", &mtu, &err);

double level = 0;
AgentID_getIndexedDouble(phy, "powerLevel", 1, &level, &err);
AgentID_setIndexedDouble(phy, "powerLevel", 1, -10, &level, &err);

Map *all = AgentID_getAll(phy, &err);
for (size_t i = 0; i < Map_size(all); i++) printf("%s\n", Map_key(all, i));
unet_free(all);
unet_free(phy);
```

A getter returns true if the parameter has a value. A setter returns true if the agent reports the parameter after the change. A setter of a number or a flag, such as `AgentID_setDouble()`, also stores the reported value where its second-last argument points, if that is not `NULL`. A setter of a text or an array has no such argument. `AgentID_getAllIndexed()` reads all the indexed parameters at an index. A parameter whose value is a Java enum is read with `AgentID_getString()` and set with `AgentID_setString()`, as text such as `"UP"`.

## Messages

`unetsocket.h` declares a struct for each message class of UnetStack, with the fields of the Java class. A message is made with the defaults of its class by `new_...()`, which also takes the fields to set, and is sent to an agent with `AgentID_request()` or `AgentID_send()`:

```c
AgentID *bb = UnetSocket_agentForService(sock, Services_BASEBAND, &err);
RecordBasebandSignalReq *req = new_RecordBasebandSignalReq(.recLength = SomeInt(1024));
Message *rsp = AgentID_request(bb, Message, req, 5000, &err);
if (rsp != NULL && rsp->perf == Performative_AGREE) { /* accepted */ }
unet_free(rsp);
```

`UnetSocket_getGateway()` gives the gateway of the socket, to subscribe to topics and to receive messages other than datagrams:

```c
Gateway *gw = UnetSocket_getGateway(sock);
RxBasebandSignalNtf *ntf =
    Gateway_receiveReply(gw, RxBasebandSignalNtf, req->messageID, 10000, &err);
unet_free(ntf);
```

A field that can be absent in Java has a type that can be unset: `MaybeBool`, `MaybeInt` or `MaybeLong` with the field `isSet`, a pointer that is `NULL`, an array of length 0, or a `float` or `double` that is `NAN`. An enum of UnetStack, such as `Priority`, is a C enum with values such as `Priority_HIGH`.

The functions and types of the gateway are declared in `fjage.h`, which `unetsocket.h` includes.

## Baseband signals

A signal is a `FloatArray` with the fields `data`, `length` and `isComplex`. `Floats(data, length)` makes a real one, for a passband signal, and `ComplexFloats(data, length)` a complex one, for a baseband signal. In a complex signal, `data` holds the real and imaginary part of each sample in turn, and `length` counts the samples.

`TxBasebandSignalReq_setSignal(req, signal, fc)` puts a signal into a request to transmit it, and checks that the two agree: a complex signal needs a carrier frequency that is not 0, and a real signal needs 0. It returns false, and leaves the request unchanged, if they do not. A baseband signal must have the carrier frequency of the modem, which the baseband agent reports as its parameter `carrierFrequency`.

## Names

The functions of the socket start with `UnetSocket_`. The message classes, enums and constants of UnetStack have two names: one with the prefix `unet_`, such as `unet_DatagramReq` and `unet_Protocol_USER`, and a short one without it, such as `DatagramReq` and `Protocol_USER`.

If a short name clashes with a name of the program, define `UNET_NO_SHORT_NAMES` before including the header. Only the names with the prefix are then declared. This also turns off the short names of the gateway, which are then used with their prefix `fjage_`, such as `fjage_AgentID`.

## Constants

The constants of UnetStack are `Protocol_...`, `Services_...`, `Topics_...`, `Address_BROADCAST` and `MimeType_...`, such as `Protocol_USER` and `Services_DATAGRAM`.
