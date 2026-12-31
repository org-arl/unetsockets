/*
 * UnetSocket API for C++17: communicate over an underwater network through a
 * node running UnetStack.
 *
 * Header-only, over the C functions of the library. Everything is in the
 * namespace unetsocket. The library contains the fjåge C++ gateway, declared
 * in fjage.hpp, which this header includes. A socket gives access to its
 * gateway, for the agents and parameters of the node.
 *
 * Errors: a failed call throws unetsocket::Error or a class derived from it.
 * A wrong argument throws std::invalid_argument. An expected outcome, such
 * as a timeout of receive() or an unknown node name, gives false or an empty
 * optional.
 *
 * Threads: a socket may be shared between threads, but only one thread at a
 * time should wait in receive().
 */

#ifndef UNETSOCKET_HPP
#define UNETSOCKET_HPP

#include <fjage.hpp>
#include <unetsocket.h>
#include <unetsocket/messages.hpp>

#include <cmath>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace unetsocket {

using fjage::AgentID;
using fjage::DoubleArray;
using fjage::FloatArray;
using fjage::Gateway;
using fjage::GenericMessage;
using fjage::Map;
using fjage::Message;
using fjage::NO_INDEX;
using fjage::Options;
using fjage::Performative;

/* Every error is an Error. The classes derived from it say what went wrong. */
using Error = fjage::FjageError;
using TimeoutError = fjage::FjageTimeoutError;
using fjage::AuthFailureError;
using fjage::ConnectionFailedError;
using fjage::ConnectionLostError;
using fjage::GatewayClosedError;
using fjage::ParameterUnavailableError;
using fjage::ProtocolError;

namespace Address {
constexpr int32_t BROADCAST = unet_Address_BROADCAST;
}

/* A socket carries the protocols DATA and USER to MAX. The numbers in between are reserved for the
 * agents of the stack. */
namespace Protocol {
constexpr int32_t DATA = unet_Protocol_DATA;
constexpr int32_t RANGING = unet_Protocol_RANGING;
constexpr int32_t LINK = unet_Protocol_LINK;
constexpr int32_t REMOTE = unet_Protocol_REMOTE;
constexpr int32_t MAC = unet_Protocol_MAC;
constexpr int32_t ROUTING = unet_Protocol_ROUTING;
constexpr int32_t TRANSPORT = unet_Protocol_TRANSPORT;
constexpr int32_t ROUTE_MAINTENANCE = unet_Protocol_ROUTE_MAINTENANCE;
constexpr int32_t WORMHOLE = unet_Protocol_WORMHOLE;
constexpr int32_t LINK2 = unet_Protocol_LINK2;
constexpr int32_t ENCRYPTED_LINK = unet_Protocol_ENCRYPTED_LINK;
constexpr int32_t USER = unet_Protocol_USER;
constexpr int32_t MAX = unet_Protocol_MAX;
} // namespace Protocol

namespace Topics {
constexpr const char *PARAMCHANGE = unet_Topics_PARAMCHANGE;
constexpr const char *LIFECYCLE = unet_Topics_LIFECYCLE;
constexpr const char *DATAGRAM = unet_Topics_DATAGRAM;
constexpr const char *SYSTEM = unet_Topics_SYSTEM;
} // namespace Topics

namespace Services {
constexpr const char *NODE_INFO = unet_Services_NODE_INFO;
constexpr const char *ADDRESS_RESOLUTION = unet_Services_ADDRESS_RESOLUTION;
constexpr const char *DATAGRAM = unet_Services_DATAGRAM;
constexpr const char *PHYSICAL = unet_Services_PHYSICAL;
constexpr const char *RANGING = unet_Services_RANGING;
constexpr const char *BASEBAND = unet_Services_BASEBAND;
constexpr const char *LINK = unet_Services_LINK;
constexpr const char *LINK_TUNING = unet_Services_LINK_TUNING;
constexpr const char *MAC = unet_Services_MAC;
constexpr const char *ROUTING = unet_Services_ROUTING;
constexpr const char *ROUTE_MAINTENANCE = unet_Services_ROUTE_MAINTENANCE;
constexpr const char *TRANSPORT = unet_Services_TRANSPORT;
constexpr const char *REMOTE = unet_Services_REMOTE;
constexpr const char *SCHEDULER = unet_Services_SCHEDULER;
constexpr const char *DEVICE_INFO = unet_Services_DEVICE_INFO;
constexpr const char *DOA = unet_Services_DOA;
constexpr const char *SHELL = fjage::Services::SHELL;
} // namespace Services

namespace MimeType {
constexpr const char *TEXT = unet_MimeType_TEXT;
constexpr const char *BIN = unet_MimeType_BIN;
constexpr const char *CMD = unet_MimeType_CMD;
constexpr const char *CHAT = unet_MimeType_CHAT;
constexpr const char *UDP_PORTAL = unet_MimeType_UDP_PORTAL;
} // namespace MimeType

/* The bytes of a datagram to send: a vector, a string, or a pointer and a length. They are not
 * copied, and must stay valid until send() returns. */
struct Bytes {
  const uint8_t *data;
  size_t length;

  Bytes(const uint8_t *data, size_t length) : data(data), length(length) {}
  Bytes(const std::vector<uint8_t> &bytes) : data(bytes.data()), length(bytes.size()) {}
  Bytes(const std::string &text)
      : data(reinterpret_cast<const uint8_t *>(text.data())), length(text.size()) {}
  Bytes(const char *text)
      : data(reinterpret_cast<const uint8_t *>(text)), length(std::strlen(text)) {}
};

/*
 * A socket to send and receive datagrams. Closed and released when it goes
 * out of scope.
 */
class UnetSocket {
public:
  /* How long send() waits. */
  static constexpr int NON_BLOCKING = UnetSocket_NON_BLOCKING;
  static constexpr int BLOCKING = UnetSocket_BLOCKING;
  static constexpr int SEMI_BLOCKING = UnetSocket_SEMI_BLOCKING;

  /* Opens a socket through the node at the given host name and TCP port. The options are those
   * of the gateway that the socket uses. Throws fjage::ConnectionFailedError if the connection
   * cannot be made. */
  UnetSocket(const std::string &hostname, int32_t port, const Options &options = Options())
      : sock_(open(hostname, port, options)),
        gw_(fjage::native::borrowGateway(UnetSocket_getGateway(sock_))) {}

  /* A socket that has been moved from must not be used. */
  UnetSocket(UnetSocket &&other) noexcept
      : sock_(std::exchange(other.sock_, nullptr)), gw_(std::move(other.gw_)) {}
  UnetSocket(const UnetSocket &) = delete;
  UnetSocket &operator=(const UnetSocket &) = delete;
  UnetSocket &operator=(UnetSocket &&) = delete;

  /* No other thread may be using the socket. */
  ~UnetSocket() { unet_free(sock_); }

  /* Closes the socket and wakes every blocked call on it. Those calls, and later ones, throw
   * fjage::GatewayClosedError. */
  void close() { UnetSocket_close(sock_); }
  bool isClosed() const { return UnetSocket_isClosed(sock_); }

  /* Binds the socket to a protocol number, so that it receives only datagrams of that protocol.
   * Returns false if the socket cannot carry the protocol. */
  bool bind(int32_t protocol) { return UnetSocket_bind(sock_, protocol); }
  void unbind() { UnetSocket_unbind(sock_); }
  bool isBound() const { return UnetSocket_isBound(sock_); }

  /* Sets the destination address and protocol number that send() uses by default. Returns false
   * if the address is negative or the socket cannot carry the protocol. */
  bool connect(int32_t to, int32_t protocol) { return UnetSocket_connect(sock_, to, protocol); }
  void disconnect() { UnetSocket_disconnect(sock_); }
  bool isConnected() const { return UnetSocket_isConnected(sock_); }

  /* The address of the node that the socket is opened through, or -1 if it is not known. */
  int32_t getLocalAddress() const {
    int err = UNET_OK;
    int32_t address = UnetSocket_getLocalAddress(sock_, &err);
    fjage::native::check(err, "getLocalAddress");
    return address;
  }
  /* -1 if the socket is not bound. */
  int32_t getLocalProtocol() const { return UnetSocket_getLocalProtocol(sock_); }
  /* -1 if the socket is not connected. */
  int32_t getRemoteAddress() const { return UnetSocket_getRemoteAddress(sock_); }
  int32_t getRemoteProtocol() const { return UnetSocket_getRemoteProtocol(sock_); }

  /* The longest wait of receive() in milliseconds: 0 to not wait, and -1, the default, to wait
   * until a datagram arrives. */
  void setTimeout(int64_t millis) { UnetSocket_setTimeout(sock_, millis); }
  int64_t getTimeout() const { return UnetSocket_getTimeout(sock_); }

  /* The longest wait for the node to answer a request of the socket, in milliseconds. 5000 by
   * default. */
  void setRequestTimeout(int64_t millis) {
    if (millis < 0)
      throw std::invalid_argument("setRequestTimeout: " + std::to_string(millis) +
                                  " is not a timeout");
    UnetSocket_setRequestTimeout(sock_, millis);
  }
  int64_t getRequestTimeout() const { return UnetSocket_getRequestTimeout(sock_); }

  /* One of NON_BLOCKING, SEMI_BLOCKING and BLOCKING. */
  void setSendMode(int mode) {
    if (mode != NON_BLOCKING && mode != SEMI_BLOCKING && mode != BLOCKING)
      throw std::invalid_argument("setSendMode: " + std::to_string(mode) + " is not a send mode");
    UnetSocket_setSendMode(sock_, mode);
  }
  int getSendMode() const { return UnetSocket_getSendMode(sock_); }

  /* The time to live of a datagram that is sent, in seconds. NaN, the default, sets no limit. */
  void setTtl(float seconds) { UnetSocket_setTtl(sock_, seconds); }
  float getTtl() const { return UnetSocket_getTtl(sock_); }

  void setPriority(Priority priority) { UnetSocket_setPriority(sock_, static_cast<int>(priority)); }
  Priority getPriority() const { return static_cast<Priority>(UnetSocket_getPriority(sock_)); }

  void setRobustness(Robustness robustness) {
    UnetSocket_setRobustness(sock_, static_cast<int>(robustness));
  }
  Robustness getRobustness() const {
    return static_cast<Robustness>(UnetSocket_getRobustness(sock_));
  }

  /* Whether a datagram is to be delivered reliably. Empty, the default, leaves the choice to the
   * node. */
  void setReliability(std::optional<bool> reliability) {
    UnetSocket_setReliability_(sock_, reliability ? *reliability : -1);
  }
  std::optional<bool> getReliability() const {
    int reliability = UnetSocket_getReliability_(sock_);
    return reliability < 0 ? std::nullopt : std::optional<bool>(reliability != 0);
  }

  /* The route tag of a datagram that is sent. */
  void setRoute(const std::optional<std::string> &route) {
    UnetSocket_setRoute(sock_, textOrNull(route));
  }
  std::optional<std::string> getRoute() const { return taken(UnetSocket_getRoute(sock_)); }

  /* If the MIME type, message class, remote recipient or mailbox is set, send() sends a remote
   * message, which carries only the protocol DATA. */
  void setMimeType(const std::optional<std::string> &mimeType) {
    UnetSocket_setMimeType(sock_, textOrNull(mimeType));
  }
  std::optional<std::string> getMimeType() const { return taken(UnetSocket_getMimeType(sock_)); }

  void setMessageClass(const std::optional<std::string> &messageClass) {
    UnetSocket_setMessageClass(sock_, textOrNull(messageClass));
  }
  std::optional<std::string> getMessageClass() const {
    return taken(UnetSocket_getMessageClass(sock_));
  }

  void setRemoteRecipient(const std::optional<std::string> &remoteRecipient) {
    UnetSocket_setRemoteRecipient(sock_, textOrNull(remoteRecipient));
  }
  std::optional<std::string> getRemoteRecipient() const {
    return taken(UnetSocket_getRemoteRecipient(sock_));
  }

  void setMailbox(const std::optional<std::string> &mailbox) {
    UnetSocket_setMailbox(sock_, textOrNull(mailbox));
  }
  std::optional<std::string> getMailbox() const { return taken(UnetSocket_getMailbox(sock_)); }

  /* The agent that datagrams are sent to. If none was set, the socket chooses one among the
   * agents that provide the datagram service, and the getter gives an empty optional if there are
   * none. Setting an empty optional lets the socket choose again. */
  void setServiceProvider(const std::optional<AgentID> &provider) {
    fjage_AgentID *handle =
        provider ? fjage_Gateway_agent(UnetSocket_getGateway(sock_), provider->getName().c_str())
                 : nullptr;
    UnetSocket_setServiceProvider(sock_, handle);
    unet_free(handle);
  }
  std::optional<AgentID> getServiceProvider() const {
    int err = UNET_OK;
    fjage_AgentID *handle = UnetSocket_getServiceProvider(sock_, &err);
    fjage::native::check(err, "getServiceProvider");
    if (handle == nullptr)
      return std::nullopt;
    std::string name = fjage_AgentID_getName(handle);
    unet_free(handle);
    return gw_.agent(name);
  }

  /*
   * Sends a datagram. Without an address, it goes to the destination set by connect(), and
   * send() returns false if the socket is not connected. Without a protocol number, it has the
   * protocol set by connect(), or DATA.
   *
   * Returns true if the node accepted the datagram and, depending on the send mode and
   * reliability, transmitted or delivered it. Returns false if it could not be sent: the address
   * is negative, the socket cannot carry the protocol, no agent provides the datagram service, or
   * the node refused the datagram or failed to deliver it. Throws fjage::FjageTimeoutError if
   * the node does not answer.
   */
  bool send(Bytes data) {
    int err = UNET_OK;
    bool sent = UnetSocket_send(sock_, data.data, data.length, &err);
    fjage::native::check(err, "send");
    return sent;
  }
  bool send(Bytes data, int32_t to) { return send(data, to, getRemoteProtocol()); }
  bool send(Bytes data, int32_t to, int32_t protocol) {
    int err = UNET_OK;
    bool sent = UnetSocket_sendTo(sock_, data.data, data.length, to, protocol, &err);
    fjage::native::check(err, "send");
    return sent;
  }

  /*
   * Sends a datagram request that the caller has built: a DatagramReq or one of its child classes
   * in this library, such as TxFrameReq.
   *
   * The request is sent as it is, so the attributes of the socket do not apply to it, except the
   * send mode. Its own reliability decides whether a semi-blocking send waits for delivery. A
   * request without a recipient goes to the service provider of the socket.
   *
   * Returns as the other forms do, and false if the message is not a datagram request.
   */
  bool send(const fjage::Message &req) {
    fjage::native::MessageStruct message(req, UnetSocket_getGateway(sock_));
    int err = UNET_OK;
    bool sent = UnetSocket_sendRequest_(sock_, message.get(), &err);
    fjage::native::check(err, "send");
    return sent;
  }

  /*
   * Receives a datagram: one of the bound protocol, or, if the socket is not bound, of any
   * protocol that a socket can carry. Waits until a datagram arrives, the timeout of the socket
   * passes, or cancel() is called, and gives an empty optional in the last two cases.
   */
  std::optional<DatagramNtf> receive() {
    int err = UNET_OK;
    void *ntf = UnetSocket_receive_(sock_, DatagramNtf::fjageType(), &err);
    fjage::native::check(err, "receive");
    return fjage::native::takeMessage<DatagramNtf>(ntf);
  }

  /* Makes a receive() that is waiting return at once. Does nothing if none is waiting. The
   * cancel travels through the node, so it has no effect while the connection is down. */
  void cancel() { UnetSocket_cancel(sock_); }

  /* The gateway that the socket uses. It is valid as long as the socket is, and closing it closes
   * the socket. */
  Gateway &getGateway() { return gw_; }

  /* An agent that provides a service, if there is one. */
  std::optional<AgentID> agentForService(const std::string &service) {
    return gw_.agentForService(service);
  }

  /* All the agents that provide a service. */
  std::vector<AgentID> agentsForService(const std::string &service) {
    return gw_.agentsForService(service);
  }

  /* The agent of a given name. */
  AgentID agent(const std::string &name) { return gw_.agent(name); }

  /* The address of the node of a given name, if the name is known. */
  std::optional<int32_t> host(const std::string &nodeName) const {
    int err = UNET_OK;
    int32_t address = UnetSocket_host(sock_, nodeName.c_str(), &err);
    fjage::native::check(err, "host");
    return address < 0 ? std::nullopt : std::optional<int32_t>(address);
  }

private:
  static unet_UnetSocket *open(const std::string &hostname, int32_t port, const Options &options) {
    fjage_Options native;
    fjage_Options_init(&native);
    native.queueSize = options.queueSize;
    native.sendQueueSize = options.sendQueueSize;
    native.reconnect = options.reconnect;
    native.reconnectDelay = options.reconnectDelay;
    native.connectTimeout = options.connectTimeout;
    native.timeout = options.timeout;
    native.directoryTimeout = options.directoryTimeout;
    native.credentials = options.credentials ? options.credentials->c_str() : nullptr;
    native.failFast = options.failFast;
    int err = UNET_OK;
    unet_UnetSocket *sock = UnetSocket_new_(hostname.c_str(), port, &native, &err);
    fjage::native::check(err, "socket to " + hostname + ":" + std::to_string(port));
    return sock;
  }

  static const char *textOrNull(const std::optional<std::string> &text) {
    return text ? text->c_str() : nullptr;
  }

  static std::optional<std::string> taken(char *text) {
    if (text == nullptr)
      return std::nullopt;
    std::string copy = text;
    unet_free(text);
    return copy;
  }

  unet_UnetSocket *sock_;
  mutable Gateway gw_;
};

/*
 * Puts a signal into a request to transmit it, with its carrier frequency in Hz. A complex signal
 * is a baseband signal, and needs a carrier frequency that is not 0. A real signal is a passband
 * signal, and its carrier frequency must be 0. Throws std::invalid_argument if the two do not
 * agree.
 */
inline void setSignal(TxBasebandSignalReq &req, FloatArray signal, float fc) {
  if (signal.isComplex() && fc == 0)
    throw std::invalid_argument("setSignal: fc must not be 0 for a complex (baseband) signal");
  if (!signal.isComplex() && fc != 0)
    throw std::invalid_argument("setSignal: fc must be 0 for a real (passband) signal");
  req.signal = std::move(signal);
  req.fc = fc;
}

} // namespace unetsocket

#endif /* UNETSOCKET_HPP */
