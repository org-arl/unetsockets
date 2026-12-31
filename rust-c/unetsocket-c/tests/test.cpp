/*
 * Tests of the C++ interface against a two-node UnetStack simulation.
 *
 * They run only when the environment variable UNET_TEST_PORT gives the API
 * port of node A; node B is expected on the next port.
 */

#include <unetsocket.hpp>

#include <chrono>
#include <cmath>
#include <complex>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <thread>
#include <vector>

using namespace unetsocket;

static int checks = 0;
static int failures = 0;

#define CHECK(condition)                                                                           \
  do {                                                                                             \
    checks++;                                                                                      \
    if (!(condition)) {                                                                            \
      failures++;                                                                                  \
      std::printf("  FAILED %s:%d: %s\n", __FILE__, __LINE__, #condition);                         \
    }                                                                                              \
  } while (0)

#define CHECK_THROWS(expression, Exception)                                                        \
  do {                                                                                             \
    bool thrown = false;                                                                           \
    try {                                                                                          \
      (void)(expression);                                                                          \
    } catch (const Exception &) {                                                                  \
      thrown = true;                                                                               \
    }                                                                                              \
    checks++;                                                                                      \
    if (!thrown) {                                                                                 \
      failures++;                                                                                  \
      std::printf("  FAILED %s:%d: %s does not throw %s\n", __FILE__, __LINE__, #expression,       \
                  #Exception);                                                                     \
    }                                                                                              \
  } while (0)

static int32_t port;

struct Nodes {
  UnetSocket a{"localhost", port};
  UnetSocket b{"localhost", port + 1};
  int32_t addressA = a.getLocalAddress();
  int32_t addressB = b.getLocalAddress();
};

static double secondsSince(std::chrono::steady_clock::time_point start) {
  return std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
}

static std::string textOf(const DatagramNtf &ntf) {
  return ntf.data ? std::string(ntf.data->begin(), ntf.data->end()) : std::string();
}

/* Receives a datagram and checks its sender and text. Returns its protocol, or -1. */
static int32_t expectDatagram(UnetSocket &sock, int32_t from, const std::string &text) {
  sock.setTimeout(10000);
  std::optional<DatagramNtf> ntf = sock.receive();
  CHECK(ntf.has_value());
  if (!ntf) return -1;
  CHECK(ntf->from == from);
  CHECK(textOf(*ntf) == text);
  return ntf->protocol;
}

static void opensAndCloses(Nodes &n) {
  CHECK(!n.a.isClosed());
  n.a.close();
  CHECK(n.a.isClosed());
  n.a.close();
  CHECK_THROWS(n.a.send("x", n.addressB, Protocol::USER), GatewayClosedError);
  CHECK_THROWS(n.a.receive(), GatewayClosedError);
  CHECK_THROWS(n.a.host("B"), Error);
  UnetSocket moved(std::move(n.b));
  CHECK(moved.getLocalAddress() == n.addressB);
}

static void closesWithItsGateway(Nodes &n) {
  n.a.getGateway().close();
  CHECK(n.a.isClosed());
  CHECK_THROWS(n.a.receive(), GatewayClosedError);
}

static void reportsANodeThatCannotBeReached(Nodes &) {
  CHECK_THROWS(UnetSocket("localhost", 1), ConnectionFailedError);
  CHECK_THROWS(UnetSocket("localhost", 1), Error);
}

static void bindsAndUnbinds(Nodes &n) {
  CHECK(!n.a.isBound());
  CHECK(n.a.getLocalProtocol() == -1);
  CHECK(n.a.bind(Protocol::USER));
  CHECK(n.a.isBound());
  CHECK(n.a.getLocalProtocol() == Protocol::USER);
  CHECK(n.a.bind(Protocol::DATA));
  CHECK(!n.a.bind(Protocol::DATA + 1));
  CHECK(!n.a.bind(Protocol::MAX + 1));
  CHECK(n.a.getLocalProtocol() == Protocol::DATA);
  n.a.unbind();
  CHECK(!n.a.isBound());
}

static void connectsAndDisconnects(Nodes &n) {
  CHECK(!n.a.isConnected());
  CHECK(n.a.getRemoteAddress() == -1);
  CHECK(n.a.getRemoteProtocol() == Protocol::DATA);
  CHECK(n.a.connect(n.addressB, Protocol::USER));
  CHECK(n.a.isConnected());
  CHECK(n.a.getRemoteAddress() == n.addressB);
  CHECK(n.a.getRemoteProtocol() == Protocol::USER);
  CHECK(!n.a.connect(-1, Protocol::USER));
  CHECK(!n.a.connect(n.addressB, Protocol::USER - 1));
  CHECK(n.a.getRemoteAddress() == n.addressB);
  n.a.disconnect();
  CHECK(!n.a.isConnected());
  CHECK(n.a.getRemoteProtocol() == Protocol::DATA);
}

static void keepsAttributes(Nodes &n) {
  UnetSocket &s = n.a;
  CHECK(s.getTimeout() == -1);
  s.setTimeout(250);
  CHECK(s.getTimeout() == 250);
  CHECK(s.getRequestTimeout() == 5000);
  s.setRequestTimeout(1000);
  CHECK(s.getRequestTimeout() == 1000);
  CHECK_THROWS(s.setRequestTimeout(-1), std::invalid_argument);
  CHECK(s.getSendMode() == UnetSocket::SEMI_BLOCKING);
  s.setSendMode(UnetSocket::BLOCKING);
  CHECK(s.getSendMode() == UnetSocket::BLOCKING);
  CHECK_THROWS(s.setSendMode(7), std::invalid_argument);
  CHECK(std::isnan(s.getTtl()));
  s.setTtl(30);
  CHECK(s.getTtl() == 30);
  CHECK(s.getPriority() == Priority::NORMAL);
  s.setPriority(Priority::HIGH);
  CHECK(s.getPriority() == Priority::HIGH);
  CHECK(s.getRobustness() == Robustness::NORMAL);
  s.setRobustness(Robustness::ROBUST);
  CHECK(s.getRobustness() == Robustness::ROBUST);
  CHECK(!s.getReliability());
  s.setReliability(false);
  CHECK(s.getReliability() == false);
  s.setReliability(true);
  CHECK(s.getReliability() == true);
  s.setReliability(std::nullopt);
  CHECK(!s.getReliability());
  CHECK(!s.getRoute());
  s.setRoute("r1");
  CHECK(s.getRoute() == "r1");
  CHECK(!s.getMimeType());
  s.setMimeType(MimeType::TEXT);
  CHECK(s.getMimeType() == MimeType::TEXT);
  CHECK(!s.getMessageClass());
  s.setMessageClass("org.example.Msg");
  CHECK(s.getMessageClass() == "org.example.Msg");
  CHECK(!s.getRemoteRecipient());
  s.setRemoteRecipient("shell");
  CHECK(s.getRemoteRecipient() == "shell");
  CHECK(!s.getMailbox());
  s.setMailbox("box");
  CHECK(s.getMailbox() == "box");
  s.setMailbox(std::nullopt);
  CHECK(!s.getMailbox());
  AgentID phy = s.agent("phy");
  s.setServiceProvider(phy);
  CHECK(s.getServiceProvider() == phy);
  s.setServiceProvider(std::nullopt);
  CHECK(s.getServiceProvider().has_value() && s.getServiceProvider() != phy);
}

static void looksUpNodesAndAgents(Nodes &n) {
  CHECK(n.addressA >= 0 && n.addressB >= 0 && n.addressA != n.addressB);
  CHECK(n.a.host("B") == n.addressB);
  CHECK(n.b.host("A") == n.addressA);
  std::optional<AgentID> phy = n.a.agentForService(Services::PHYSICAL);
  CHECK(phy && phy->getName() == "phy");
  CHECK(!n.a.agentForService("org.example.NoSuchService"));
  std::vector<AgentID> providers = n.a.agentsForService(Services::DATAGRAM);
  CHECK(providers.size() > 1);
  bool found = false;
  for (const AgentID &provider : providers) found = found || provider == *phy;
  CHECK(found);
  CHECK(n.a.agentsForService("org.example.NoSuchService").empty());
  CHECK(n.a.agent("phy") == *phy);
  CHECK(&n.a.getGateway() == &n.a.getGateway());
}

static void refusesWhatCannotBeSent(Nodes &n) {
  CHECK(!n.a.send("x"));
  CHECK(!n.a.send("x", -1, Protocol::USER));
  CHECK(!n.a.send("x", n.addressB, Protocol::USER - 1));
  CHECK(!n.a.send("x", n.addressB, Protocol::MAX + 1));
  n.a.setMailbox("box");
  CHECK(!n.a.send("x", n.addressB, Protocol::USER));
  n.a.setMailbox(std::nullopt);
  n.a.setServiceProvider(n.a.agent("phy"));
  CHECK(!n.a.send(std::vector<uint8_t>(100000), n.addressB, Protocol::USER));
}

static void reportsAnAgentThatDoesNotAnswer(Nodes &n) {
  n.a.setRequestTimeout(500);
  n.a.setServiceProvider(n.a.agent("no-such-agent"));
  auto start = std::chrono::steady_clock::now();
  CHECK_THROWS(n.a.send("x", n.addressB, Protocol::USER), TimeoutError);
  CHECK(secondsSince(start) < 3);
}

static void sendsAndReceives(Nodes &n) {
  CHECK(n.b.bind(Protocol::USER));
  CHECK(n.a.send("to an address", n.addressB, Protocol::USER));
  CHECK(expectDatagram(n.b, n.addressA, "to an address") == Protocol::USER);
  CHECK(n.a.connect(n.addressB, Protocol::USER));
  CHECK(n.a.send(std::string("connected")));
  CHECK(expectDatagram(n.b, n.addressA, "connected") == Protocol::USER);
  std::vector<uint8_t> bytes = {'b', 'y', 't', 'e', 's'};
  CHECK(n.a.send(bytes, n.addressB));
  CHECK(expectDatagram(n.b, n.addressA, "bytes") == Protocol::USER);
}

static void receivesOnlyTheBoundProtocol(Nodes &n) {
  CHECK(n.b.bind(Protocol::USER + 1));
  CHECK(n.a.send("other", n.addressB, Protocol::USER));
  CHECK(n.a.send("bound", n.addressB, Protocol::USER + 1));
  CHECK(expectDatagram(n.b, n.addressA, "bound") == Protocol::USER + 1);
  n.b.setTimeout(0);
  CHECK(!n.b.receive());
}

static void receivesAnyProtocolWhenUnbound(Nodes &n) {
  CHECK(n.a.send("data", n.addressB, Protocol::DATA));
  CHECK(expectDatagram(n.b, n.addressA, "data") == Protocol::DATA);
  CHECK(n.a.send("user", n.addressB, Protocol::USER + 2));
  CHECK(expectDatagram(n.b, n.addressA, "user") == Protocol::USER + 2);
}

static void stopsWaitingAtTheTimeout(Nodes &n) {
  n.a.bind(Protocol::USER);
  n.a.setTimeout(0);
  auto start = std::chrono::steady_clock::now();
  CHECK(!n.a.receive());
  CHECK(secondsSince(start) < 0.3);
  n.a.setTimeout(500);
  start = std::chrono::steady_clock::now();
  CHECK(!n.a.receive());
  CHECK(secondsSince(start) >= 0.45);
  CHECK(secondsSince(start) < 3);
}

static void receivesAWaitingDatagramWithoutATimeout(Nodes &n) {
  CHECK(n.a.bind(Protocol::USER));
  CHECK(n.b.send("other", n.addressA, Protocol::USER + 1));
  CHECK(n.b.send("wanted", n.addressA, Protocol::USER));
  std::this_thread::sleep_for(std::chrono::seconds(8));
  n.a.setTimeout(0);
  std::optional<DatagramNtf> ntf = n.a.receive();
  CHECK(ntf && textOf(*ntf) == "wanted");
  CHECK(!n.a.receive());
}

static void cancelsAReceive(Nodes &n) {
  n.a.cancel();
  double waited = -1;
  std::thread receiver([&] {
    auto start = std::chrono::steady_clock::now();
    if (!n.a.receive()) waited = secondsSince(start);
  });
  std::this_thread::sleep_for(std::chrono::milliseconds(500));
  n.a.cancel();
  receiver.join();
  CHECK(waited >= 0.4);
  CHECK(waited < 5);
  n.a.setTimeout(0);
  CHECK(!n.a.receive());
}

static void sendsInEachMode(Nodes &n) {
  CHECK(n.b.bind(Protocol::USER));
  n.a.setSendMode(UnetSocket::NON_BLOCKING);
  CHECK(n.a.send("non-blocking", n.addressB, Protocol::USER));
  expectDatagram(n.b, n.addressA, "non-blocking");
  n.a.setSendMode(UnetSocket::SEMI_BLOCKING);
  auto start = std::chrono::steady_clock::now();
  CHECK(n.a.send("semi-blocking", n.addressB, Protocol::USER));
  double accepted = secondsSince(start);
  expectDatagram(n.b, n.addressA, "semi-blocking");
  n.a.setSendMode(UnetSocket::BLOCKING);
  start = std::chrono::steady_clock::now();
  CHECK(n.a.send("blocking", n.addressB, Protocol::USER));
  double transmitted = secondsSince(start);
  expectDatagram(n.b, n.addressA, "blocking");
  CHECK(transmitted >= 0.3);
  CHECK(transmitted > accepted);
}

static void sendsThroughItsOwnNode(Nodes &n) {
  CHECK(n.b.bind(Protocol::USER));
  n.a.setServiceProvider(n.b.agentForService(Services::LINK));
  CHECK(n.a.send("own node", n.addressB, Protocol::USER));
  expectDatagram(n.b, n.addressA, "own node");
}

static void waitsForAFrameThatTheModemTransmits(Nodes &n) {
  CHECK(n.b.bind(Protocol::USER));
  n.a.setServiceProvider(n.a.agentForService(Services::PHYSICAL));
  n.a.setSendMode(UnetSocket::BLOCKING);
  CHECK(n.a.send("frame", n.addressB, Protocol::USER));
  expectDatagram(n.b, n.addressA, "frame");
}

static void sendsARequestThatTheCallerBuilds(Nodes &n) {
  CHECK(n.b.bind(Protocol::USER));
  DatagramReq datagram;
  datagram.data = std::vector<uint8_t>{'b', 'u', 'i', 'l', 't'};
  datagram.to = n.addressB;
  datagram.protocol = Protocol::USER;
  CHECK(n.a.send(datagram));
  expectDatagram(n.b, n.addressA, "built");

  TxFrameReq frame;
  frame.data = std::vector<uint8_t>{'f', 'r', 'a', 'm', 'e'};
  frame.to = n.addressB;
  frame.protocol = Protocol::USER;
  frame.recipient = n.a.agentForService(Services::PHYSICAL);
  n.a.setServiceProvider(n.a.agent("nobody"));
  n.a.setSendMode(UnetSocket::BLOCKING);
  CHECK(n.a.send(frame));
  expectDatagram(n.b, n.addressA, "frame");

  DatagramReq reserved;
  reserved.to = n.addressB;
  reserved.protocol = Protocol::USER - 1;
  CHECK(!n.a.send(reserved));
  CHECK(!n.a.send(AddressResolutionReq()));
}

static void deliversReliably(Nodes &n) {
  CHECK(n.b.bind(Protocol::USER));
  n.a.setReliability(true);
  CHECK(n.a.send("reliable", n.addressB, Protocol::USER));
  expectDatagram(n.b, n.addressA, "reliable");
  int32_t nobody = 1;
  while (nobody == n.addressA || nobody == n.addressB) nobody++;
  CHECK(!n.a.send("lost", nobody, Protocol::USER));
}

static void sendsARemoteMessage(Nodes &n) {
  std::optional<AgentID> remote = n.b.agentForService(Services::REMOTE);
  CHECK(remote && n.b.getGateway().subscribe(*remote));
  n.a.setMimeType(MimeType::TEXT);
  CHECK(n.a.send("remote", n.addressB, Protocol::DATA));
  std::optional<RemoteMessageNtf> ntf = n.b.getGateway().receive<RemoteMessageNtf>(10000);
  CHECK(ntf.has_value());
  if (!ntf) return;
  CHECK(textOf(*ntf) == "remote");
  CHECK(ntf->mimeType == MimeType::TEXT);
  CHECK(ntf->from == n.addressA);
}

static void readsAndSetsParameters(Nodes &n) {
  AgentID phy = n.a.agent("phy");
  CHECK(phy.get<int32_t>("MTU").value_or(0) > 0);
  CHECK(phy.getAll().size() > 5);
  double before = phy.get<double>("powerLevel", 1).value();
  CHECK(phy.set("powerLevel", before - 1, 1) == before - 1);
  CHECK(phy.get<double>("powerLevel", 1) == before - 1);
  phy.set("powerLevel", before, 1);
  CHECK_THROWS(phy.get<int32_t>("noSuchParameter"), ParameterUnavailableError);
}

/* Sends a message to a topic that `to` has just subscribed to, again until the node has taken up
   the subscription and the message arrives. */
template <class T> static std::optional<T> relayed(UnetSocket &from, UnetSocket &to, const T &msg) {
  for (int attempt = 0; attempt < 20; attempt++) {
    from.getGateway().send(msg);
    if (auto received = to.getGateway().receive<T>(500)) return received;
  }
  return std::nullopt;
}

static void carriesTheValuesOfAParameterChange(Nodes &n) {
  UnetSocket other("localhost", port);
  AgentID topic = other.getGateway().topic("unetsocket-test");
  CHECK(other.getGateway().subscribe(topic));
  ParamChangeNtf sent;
  sent.recipient = n.a.getGateway().topic("unetsocket-test");
  sent.paramValues.set("MTU", 31);
  std::optional<ParamChangeNtf> ntf = relayed<ParamChangeNtf>(n.a, other, sent);
  CHECK(ntf && ntf->paramValues.get<int32_t>("MTU") == 31);
}

static void carriesAListOfNumbers(Nodes &n) {
  UnetSocket other("localhost", port);
  CHECK(other.getGateway().subscribe(other.getGateway().topic("unetsocket-test")));
  RouteTraceNtf sent;
  sent.recipient = n.a.getGateway().topic("unetsocket-test");
  const std::vector<int32_t> hops{1, 2, 3};
  sent.trace = hops;
  std::optional<RouteTraceNtf> ntf = relayed<RouteTraceNtf>(n.a, other, sent);
  CHECK(ntf && ntf->trace == hops);
}

static void readsAndSetsAnEnumParameter(Nodes &n) {
  AgentID link = n.a.agent("uwlink");
  CHECK(link.get<std::string>("status", n.addressB).has_value());
  CHECK(link.set("status", std::string("DOWN"), n.addressB) == "DOWN");
  CHECK(link.get<std::string>("status", n.addressB) == "DOWN");
  link.set("status", std::string("UP"), n.addressB);
  CHECK(link.get<std::string>("status", n.addressB) == "UP");
}

static void transmitsAndRecordsSignals(Nodes &n) {
  AgentID bb = n.a.agentForService(Services::BASEBAND).value();
  n.b.getGateway().subscribe(n.b.agentForService(Services::BASEBAND).value());
  float fc = bb.get<float>("carrierFrequency").value();

  std::vector<std::complex<float>> samples;
  for (int i = 0; i < 1000; i++) samples.emplace_back(std::cos(0.1f * i), std::sin(0.1f * i));
  TxBasebandSignalReq tx;
  CHECK_THROWS(setSignal(tx, FloatArray(samples), 0), std::invalid_argument);
  CHECK_THROWS(setSignal(tx, FloatArray(std::vector<float>(10)), fc), std::invalid_argument);
  CHECK(!tx.signal);
  setSignal(tx, FloatArray(samples), fc);
  std::optional<Message> rsp = bb.request<Message>(tx, 5000);
  CHECK(rsp && rsp->perf == Performative::AGREE);
  std::optional<RxBasebandSignalNtf> ntf = n.b.getGateway().receive<RxBasebandSignalNtf>(10000);
  CHECK(ntf && ntf->fc == fc);
  CHECK(ntf && ntf->signal && ntf->signal->isComplex() && ntf->signal->size() >= samples.size());

  RecordBasebandSignalReq rec;
  rec.recLength = 256;
  rsp = bb.request<Message>(rec, 5000);
  CHECK(rsp && rsp->perf == Performative::AGREE);
  ntf = n.a.getGateway().receiveReply<RxBasebandSignalNtf>(rec, 10000);
  CHECK(ntf && ntf->signal && ntf->signal->isComplex() && ntf->signal->size() == 256);
}

static void startsMessagesWithTheDefaultsOfTheirClass(Nodes &) {
  DatagramReq req;
  CHECK(req.priority == Priority::NORMAL && req.robustness == Robustness::NORMAL);
  CHECK(std::isnan(req.ttl) && !req.reliability && !req.data);
  CHECK(RemoteTextReq().mimeType == MimeType::CHAT);
  CHECK(RemoteMessageReq().mimeType == MimeType::BIN);
  CHECK(!EditRouteReq().op);
  CHECK(std::string(toString(Priority::HIGH)) == "HIGH");
}

static void run(const char *name, void (*test)(Nodes &)) {
  int before = failures;
  try {
    Nodes nodes;
    test(nodes);
  } catch (const std::exception &e) {
    failures++;
    std::printf("  FAILED with %s\n", e.what());
  }
  std::printf("%s %s\n", failures == before ? "ok    " : "FAILED", name);
  std::fflush(stdout);
}

#define RUN(test) run(#test, test)

int main() {
  const char *text = std::getenv("UNET_TEST_PORT");
  if (text == nullptr) {
    std::printf("skipped: UNET_TEST_PORT is not set\n");
    return 0;
  }
  port = std::atoi(text);
  RUN(opensAndCloses);
  RUN(closesWithItsGateway);
  RUN(reportsANodeThatCannotBeReached);
  RUN(bindsAndUnbinds);
  RUN(connectsAndDisconnects);
  RUN(keepsAttributes);
  RUN(looksUpNodesAndAgents);
  RUN(refusesWhatCannotBeSent);
  RUN(reportsAnAgentThatDoesNotAnswer);
  RUN(sendsAndReceives);
  RUN(receivesOnlyTheBoundProtocol);
  RUN(receivesAnyProtocolWhenUnbound);
  RUN(stopsWaitingAtTheTimeout);
  RUN(receivesAWaitingDatagramWithoutATimeout);
  RUN(cancelsAReceive);
  RUN(sendsInEachMode);
  RUN(sendsThroughItsOwnNode);
  RUN(waitsForAFrameThatTheModemTransmits);
  RUN(sendsARequestThatTheCallerBuilds);
  RUN(deliversReliably);
  RUN(sendsARemoteMessage);
  RUN(readsAndSetsParameters);
  RUN(carriesTheValuesOfAParameterChange);
  RUN(carriesAListOfNumbers);
  RUN(readsAndSetsAnEnumParameter);
  RUN(transmitsAndRecordsSignals);
  RUN(startsMessagesWithTheDefaultsOfTheirClass);
  std::printf("%d checks, %d failed\n", checks, failures);
  return failures == 0 ? 0 : 1;
}
