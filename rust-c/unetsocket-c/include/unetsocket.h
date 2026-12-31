/*
 * UnetSocket API for C: communicate over an underwater network through a node
 * running UnetStack.
 *
 * The library contains the fjåge C gateway, declared in fjage.h, which this
 * header includes. A socket gives access to its gateway, for the agents and
 * parameters of the node.
 *
 * The messages, enums and constants of UnetStack are named with the prefix
 * unet_, and also without it unless UNET_NO_SHORT_NAMES is defined before
 * including this header. That also turns off the short names of fjage.h.
 *
 * Ownership: whatever the library returns as a pointer is released by the
 * caller with unet_free(), unless the function says the result is borrowed.
 *
 * Errors: a function that takes `int *err` stores UNET_OK or a UNET_ERR_...
 * code there; `err` may be NULL. An expected outcome, such as a timeout of
 * receive() or an unknown node name, is not an error.
 *
 * Threads: a socket may be shared between threads, but only one thread at a
 * time should wait in UnetSocket_receive().
 */

#ifndef UNETSOCKET_H
#define UNETSOCKET_H

#if defined(UNET_NO_SHORT_NAMES) && !defined(FJAGE_NO_SHORT_NAMES)
#define FJAGE_NO_SHORT_NAMES
#endif

#include <fjage.h>
#include <unetsocket/messages.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Other names for fjage_free() and the error codes of fjage.h. */
#define unet_free fjage_free
#define UNET_OK FJAGE_OK
#define UNET_ERR_TIMEOUT FJAGE_ERR_TIMEOUT                       /* the node did not answer in time */
#define UNET_ERR_CLOSED FJAGE_ERR_CLOSED                         /* the socket is closed, or closed during the call */
#define UNET_ERR_CONNECTION_FAILED FJAGE_ERR_CONNECTION_FAILED   /* the connection could not be made */
#define UNET_ERR_CONNECTION_LOST FJAGE_ERR_CONNECTION_LOST       /* the connection was lost during the call */
#define UNET_ERR_PARAM_UNAVAILABLE FJAGE_ERR_PARAM_UNAVAILABLE   /* the agent does not have the parameter */
#define UNET_ERR_PROTOCOL FJAGE_ERR_PROTOCOL                     /* an answer arrived, but not of the type expected */
#define UNET_ERR_INVALID_ARGUMENT FJAGE_ERR_INVALID_ARGUMENT
#define UNET_ERR_AUTH_FAILURE FJAGE_ERR_AUTH_FAILURE             /* the node denied the call or the credentials */

/* ---- Constants --------------------------------------------------------- */

enum { unet_Address_BROADCAST = 0 };

/* A socket carries the protocols DATA and USER to MAX. The numbers in between are reserved for the
 * agents of the stack. */
enum {
  unet_Protocol_DATA = 0,
  unet_Protocol_RANGING = 1,
  unet_Protocol_LINK = 2,
  unet_Protocol_REMOTE = 3,
  unet_Protocol_MAC = 4,
  unet_Protocol_ROUTING = 5,
  unet_Protocol_TRANSPORT = 6,
  unet_Protocol_ROUTE_MAINTENANCE = 7,
  unet_Protocol_WORMHOLE = 8,
  unet_Protocol_LINK2 = 9,
  unet_Protocol_ENCRYPTED_LINK = 10,
  unet_Protocol_USER = 32,
  unet_Protocol_MAX = 63
};

#define unet_Topics_PARAMCHANGE "org.arl.unet.Topics.PARAMCHANGE"
#define unet_Topics_LIFECYCLE "org.arl.unet.Topics.LIFECYCLE"
#define unet_Topics_DATAGRAM "org.arl.unet.Topics.DATAGRAM"
#define unet_Topics_SYSTEM "org.arl.unet.Topics.SYSTEM"

#define unet_Services_NODE_INFO "org.arl.unet.Services.NODE_INFO"
#define unet_Services_ADDRESS_RESOLUTION "org.arl.unet.Services.ADDRESS_RESOLUTION"
#define unet_Services_DATAGRAM "org.arl.unet.Services.DATAGRAM"
#define unet_Services_PHYSICAL "org.arl.unet.Services.PHYSICAL"
#define unet_Services_RANGING "org.arl.unet.Services.RANGING"
#define unet_Services_BASEBAND "org.arl.unet.Services.BASEBAND"
#define unet_Services_LINK "org.arl.unet.Services.LINK"
#define unet_Services_LINK_TUNING "org.arl.unet.Services.LINK_TUNING"
#define unet_Services_MAC "org.arl.unet.Services.MAC"
#define unet_Services_ROUTING "org.arl.unet.Services.ROUTING"
#define unet_Services_ROUTE_MAINTENANCE "org.arl.unet.Services.ROUTE_MAINTENANCE"
#define unet_Services_TRANSPORT "org.arl.unet.Services.TRANSPORT"
#define unet_Services_REMOTE "org.arl.unet.Services.REMOTE"
#define unet_Services_SCHEDULER "org.arl.unet.Services.SCHEDULER"
#define unet_Services_DEVICE_INFO "org.arl.unet.Services.DEVICE_INFO"
#define unet_Services_DOA "org.arl.unet.Services.DOA"

#define unet_MimeType_TEXT "text/plain"
#define unet_MimeType_BIN "application/octet-stream"
#define unet_MimeType_CMD "application/x-command"
#define unet_MimeType_CHAT "application/x-chat"
#define unet_MimeType_UDP_PORTAL "application/x-udp-portal"

/* ---- Socket ------------------------------------------------------------ */

/* In C, the socket type is also named UnetSocket. */
typedef struct unet_UnetSocket unet_UnetSocket;
#ifndef __cplusplus
typedef unet_UnetSocket UnetSocket;
#endif

/* How long UnetSocket_send() waits. */
enum {
  UnetSocket_NON_BLOCKING = 0,  /* sends the request and returns */
  UnetSocket_BLOCKING = -1,     /* waits until the datagram is transmitted or delivered */
  UnetSocket_SEMI_BLOCKING = -2 /* waits until the node accepts the datagram, and, if reliability
                                   is asked for, until it is delivered; the default */
};

unet_UnetSocket *UnetSocket_new_(const char *hostname, int32_t port, const fjage_Options *options,
                            int *err);

/* Closes the socket and wakes every blocked call on it. The socket is not released: calls on it
 * are still safe, and fail with UNET_ERR_CLOSED. unet_free() closes and releases a socket. */
void UnetSocket_close(unet_UnetSocket *sock);
bool UnetSocket_isClosed(const unet_UnetSocket *sock);

/* Binds the socket to a protocol number, so that it receives only datagrams of that protocol.
 * Returns false if the socket cannot carry the protocol. */
bool UnetSocket_bind(unet_UnetSocket *sock, int32_t protocol);
void UnetSocket_unbind(unet_UnetSocket *sock);
bool UnetSocket_isBound(const unet_UnetSocket *sock);

/* Sets the destination address and protocol number that UnetSocket_send() uses. Returns false if
 * the address is negative or the socket cannot carry the protocol. */
bool UnetSocket_connect(unet_UnetSocket *sock, int32_t to, int32_t protocol);
void UnetSocket_disconnect(unet_UnetSocket *sock);
bool UnetSocket_isConnected(const unet_UnetSocket *sock);

/* The address of the node that the socket is opened through, or -1 if it is not known. */
int32_t UnetSocket_getLocalAddress(const unet_UnetSocket *sock, int *err);
/* -1 if the socket is not bound. */
int32_t UnetSocket_getLocalProtocol(const unet_UnetSocket *sock);
/* -1 if the socket is not connected. */
int32_t UnetSocket_getRemoteAddress(const unet_UnetSocket *sock);
int32_t UnetSocket_getRemoteProtocol(const unet_UnetSocket *sock);

/* The longest wait of UnetSocket_receive() in milliseconds: 0 to not wait, and -1, the default,
 * to wait until a datagram arrives. */
void UnetSocket_setTimeout(unet_UnetSocket *sock, int64_t millis);
int64_t UnetSocket_getTimeout(const unet_UnetSocket *sock);

/* The longest wait for the node to answer a request of the socket, in milliseconds. 5000 by
 * default. */
void UnetSocket_setRequestTimeout(unet_UnetSocket *sock, int64_t millis);
int64_t UnetSocket_getRequestTimeout(const unet_UnetSocket *sock);

/* One of UnetSocket_NON_BLOCKING, UnetSocket_SEMI_BLOCKING and UnetSocket_BLOCKING. */
void UnetSocket_setSendMode(unet_UnetSocket *sock, int mode);
int UnetSocket_getSendMode(const unet_UnetSocket *sock);

/* The time to live of a datagram that is sent, in seconds. NAN, the default, sets no limit. */
void UnetSocket_setTtl(unet_UnetSocket *sock, float seconds);
float UnetSocket_getTtl(const unet_UnetSocket *sock);

/* A unet_Priority. */
void UnetSocket_setPriority(unet_UnetSocket *sock, int priority);
int UnetSocket_getPriority(const unet_UnetSocket *sock);

/* A unet_Robustness. */
void UnetSocket_setRobustness(unet_UnetSocket *sock, int robustness);
int UnetSocket_getRobustness(const unet_UnetSocket *sock);

/* 1 for true, 0 for false, and -1 for unset. */
void UnetSocket_setReliability_(unet_UnetSocket *sock, int reliability);
int UnetSocket_getReliability_(const unet_UnetSocket *sock);

/*
 * Text attributes. NULL, the default of each, means that it is not set. A getter returns a copy to
 * release with unet_free(), or NULL.
 *
 * The route is the route tag of a datagram that is sent. If the MIME type, message class, remote
 * recipient or mailbox is set, UnetSocket_send() sends a remote message, which carries only the
 * protocol DATA.
 */
void UnetSocket_setRoute(unet_UnetSocket *sock, const char *route);
char *UnetSocket_getRoute(const unet_UnetSocket *sock);
void UnetSocket_setMimeType(unet_UnetSocket *sock, const char *mimeType);
char *UnetSocket_getMimeType(const unet_UnetSocket *sock);
void UnetSocket_setMessageClass(unet_UnetSocket *sock, const char *messageClass);
char *UnetSocket_getMessageClass(const unet_UnetSocket *sock);
void UnetSocket_setRemoteRecipient(unet_UnetSocket *sock, const char *remoteRecipient);
char *UnetSocket_getRemoteRecipient(const unet_UnetSocket *sock);
void UnetSocket_setMailbox(unet_UnetSocket *sock, const char *mailbox);
char *UnetSocket_getMailbox(const unet_UnetSocket *sock);

/* The agent that datagrams are sent to. If none was set, the socket chooses one among the agents
 * that provide the datagram service, and the getter returns NULL with UNET_OK if there are none.
 * Setting NULL lets the socket choose again. */
void UnetSocket_setServiceProvider(unet_UnetSocket *sock, const fjage_AgentID *provider);
fjage_AgentID *UnetSocket_getServiceProvider(const unet_UnetSocket *sock, int *err);

/*
 * UnetSocket_send() sends a datagram to the destination set by UnetSocket_connect(), and returns
 * false if the socket is not connected. UnetSocket_sendTo() sends a datagram to a node address
 * with a protocol number.
 *
 * Each returns true if the node accepted the datagram and, depending on the send mode and
 * reliability, transmitted or delivered it. Each returns false with UNET_OK if the datagram could
 * not be sent: the address is negative, the socket cannot carry the protocol, no agent provides
 * the datagram service, or the node refused the datagram or failed to deliver it. Each fails with
 * UNET_ERR_TIMEOUT if the node does not answer.
 */
bool UnetSocket_send(unet_UnetSocket *sock, const uint8_t *data, size_t length, int *err);
bool UnetSocket_sendTo(unet_UnetSocket *sock, const uint8_t *data, size_t length, int32_t to,
                       int32_t protocol, int *err);

/*
 * UnetSocket_sendRequest(sock, req, err) sends a datagram request that the caller has built: a
 * DatagramReq or one of its child classes in this library, such as a TxFrameReq.
 *
 * The request is sent as it is, so the attributes of the socket do not apply to it, except the
 * send mode. Its own reliability decides whether a semi-blocking send waits for delivery. A
 * request without a recipient goes to the service provider of the socket. If the request has no
 * message ID, it is given one.
 *
 * Returns as UnetSocket_sendTo() does, and false if the message is not a datagram request.
 */
bool UnetSocket_sendRequest_(unet_UnetSocket *sock, void *req, int *err);
#define UnetSocket_sendRequest(sock, req, err)                                                     \
  (FJAGE_QUIET_BEGIN_ UnetSocket_sendRequest_((sock), &(req)->_hdr, (err)) FJAGE_QUIET_END_)

void *UnetSocket_receive_(unet_UnetSocket *sock, const fjage_MessageType *type, int *err);

/* Makes a UnetSocket_receive() that is waiting return at once. Does nothing if none is waiting.
 * The cancel travels through the node, so it has no effect while the connection is down. */
void UnetSocket_cancel(unet_UnetSocket *sock);

/* The gateway that the socket uses, for every function of fjage.h. Borrowed: it is valid until
 * the socket is released, and is not to be released. Closing it closes the socket. */
fjage_Gateway *UnetSocket_getGateway(const unet_UnetSocket *sock);

/* The address of the node of a given name, or -1 with UNET_OK if the name is not known. */
int32_t UnetSocket_host(const unet_UnetSocket *sock, const char *nodeName, int *err);

/* An agent that provides a service, or NULL with UNET_OK if there is none. */
#define UnetSocket_agentForService(sock, service, err)                                             \
  fjage_Gateway_agentForService(UnetSocket_getGateway(sock), (service), (err))

/* All the agents that provide a service, as an array of `*count` agent IDs. One unet_free() of
 * the array releases it and the agent IDs. */
#define UnetSocket_agentsForService(sock, service, count, err)                                     \
  fjage_Gateway_agentsForService(UnetSocket_getGateway(sock), (service), (count), (err))

/* The agent of a given name. */
#define UnetSocket_agent(sock, name) fjage_Gateway_agent(UnetSocket_getGateway(sock), (name))

#ifdef __cplusplus
}
#endif

#ifndef __cplusplus

/* Opens a socket through the node at the given host name and TCP port. `options` may be NULL for
 * the defaults of the gateway. Returns NULL with UNET_ERR_CONNECTION_FAILED if the connection
 * cannot be made. */
static inline UnetSocket *new_UnetSocket(const char *hostname, int32_t port,
                                         const fjage_Options *options, int *err) {
  unet_registerMessages();
  return UnetSocket_new_(hostname, port, options, err);
}

/* Whether a datagram is to be delivered reliably. Unset, the default, leaves the choice to the
 * node. */
static inline void UnetSocket_setReliability(UnetSocket *sock, fjage_MaybeBool reliability) {
  UnetSocket_setReliability_(sock, reliability.isSet ? reliability.value : -1);
}

static inline fjage_MaybeBool UnetSocket_getReliability(const UnetSocket *sock) {
  int reliability = UnetSocket_getReliability_(sock);
  return reliability < 0 ? fjage_UnsetBool() : fjage_SomeBool(reliability != 0);
}

/*
 * Receives a datagram: one of the bound protocol, or, if the socket is not bound, of any protocol
 * that a socket can carry. Waits until a datagram arrives, the timeout of the socket passes, or
 * UnetSocket_cancel() is called, and returns NULL with UNET_OK in the last two cases. The result
 * is a DatagramNtf * to release with unet_free().
 */
#define UnetSocket_receive(sock, err)                                                              \
  ((unet_DatagramNtf *)UnetSocket_receive_((sock), unet_DatagramNtf_type(), (err)))

/*
 * Puts a signal into a request to transmit it, with its carrier frequency in Hz. A complex signal
 * is a baseband signal, and needs a carrier frequency that is not 0. A real signal is a passband
 * signal, and its carrier frequency must be 0. Returns false, and leaves the request unchanged, if
 * the two do not agree.
 */
static inline bool unet_TxBasebandSignalReq_setSignal(unet_TxBasebandSignalReq *req,
                                                      fjage_FloatArray signal, float fc) {
  if (signal.isComplex ? fc == 0 : fc != 0)
    return false;
  req->signal = signal;
  req->fc = fc;
  return true;
}

#ifndef UNET_NO_SHORT_NAMES

#define TxBasebandSignalReq_setSignal unet_TxBasebandSignalReq_setSignal

#define Address_BROADCAST unet_Address_BROADCAST

#define Protocol_DATA unet_Protocol_DATA
#define Protocol_RANGING unet_Protocol_RANGING
#define Protocol_LINK unet_Protocol_LINK
#define Protocol_REMOTE unet_Protocol_REMOTE
#define Protocol_MAC unet_Protocol_MAC
#define Protocol_ROUTING unet_Protocol_ROUTING
#define Protocol_TRANSPORT unet_Protocol_TRANSPORT
#define Protocol_ROUTE_MAINTENANCE unet_Protocol_ROUTE_MAINTENANCE
#define Protocol_WORMHOLE unet_Protocol_WORMHOLE
#define Protocol_LINK2 unet_Protocol_LINK2
#define Protocol_ENCRYPTED_LINK unet_Protocol_ENCRYPTED_LINK
#define Protocol_USER unet_Protocol_USER
#define Protocol_MAX unet_Protocol_MAX

#define Topics_PARAMCHANGE unet_Topics_PARAMCHANGE
#define Topics_LIFECYCLE unet_Topics_LIFECYCLE
#define Topics_DATAGRAM unet_Topics_DATAGRAM
#define Topics_SYSTEM unet_Topics_SYSTEM

#define Services_NODE_INFO unet_Services_NODE_INFO
#define Services_ADDRESS_RESOLUTION unet_Services_ADDRESS_RESOLUTION
#define Services_DATAGRAM unet_Services_DATAGRAM
#define Services_PHYSICAL unet_Services_PHYSICAL
#define Services_RANGING unet_Services_RANGING
#define Services_BASEBAND unet_Services_BASEBAND
#define Services_LINK unet_Services_LINK
#define Services_LINK_TUNING unet_Services_LINK_TUNING
#define Services_MAC unet_Services_MAC
#define Services_ROUTING unet_Services_ROUTING
#define Services_ROUTE_MAINTENANCE unet_Services_ROUTE_MAINTENANCE
#define Services_TRANSPORT unet_Services_TRANSPORT
#define Services_REMOTE unet_Services_REMOTE
#define Services_SCHEDULER unet_Services_SCHEDULER
#define Services_DEVICE_INFO unet_Services_DEVICE_INFO
#define Services_DOA unet_Services_DOA

#define MimeType_TEXT unet_MimeType_TEXT
#define MimeType_BIN unet_MimeType_BIN
#define MimeType_CMD unet_MimeType_CMD
#define MimeType_CHAT unet_MimeType_CHAT
#define MimeType_UDP_PORTAL unet_MimeType_UDP_PORTAL

#endif /* !UNET_NO_SHORT_NAMES */

#endif /* !__cplusplus */

#endif /* UNETSOCKET_H */
