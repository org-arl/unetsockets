/*
 * Tests of the C interface against a two-node UnetStack simulation.
 *
 * They run only when the environment variable UNET_TEST_PORT gives the API
 * port of node A; node B is expected on the next port.
 */

#define _POSIX_C_SOURCE 200809L

#include <unetsocket.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <process.h>
#include <windows.h>
#else
#include <pthread.h>
#include <time.h>
#endif

typedef void (*Task)(void *arg);

#ifdef _WIN32

typedef HANDLE Thread;

static double seconds(void) {
  return (double)GetTickCount64() / 1e3;
}

static void sleep_ms(long millis) {
  Sleep((DWORD)millis);
}

static Task thread_task;

static unsigned __stdcall thread_main(void *arg) {
  thread_task(arg);
  return 0;
}

static void thread_start(Thread *thread, Task task, void *arg) {
  thread_task = task;
  *thread = (HANDLE)_beginthreadex(NULL, 0, thread_main, arg, 0, NULL);
}

static void thread_join(Thread *thread) {
  WaitForSingleObject(*thread, INFINITE);
  CloseHandle(*thread);
}

#else

typedef pthread_t Thread;

static double seconds(void) {
  struct timespec now;
  clock_gettime(CLOCK_MONOTONIC, &now);
  return (double)now.tv_sec + (double)now.tv_nsec / 1e9;
}

static void sleep_ms(long millis) {
  struct timespec time = {millis / 1000, (millis % 1000) * 1000000};
  nanosleep(&time, NULL);
}

static Task thread_task;

static void *thread_main(void *arg) {
  thread_task(arg);
  return NULL;
}

static void thread_start(Thread *thread, Task task, void *arg) {
  thread_task = task;
  pthread_create(thread, NULL, thread_main, arg);
}

static void thread_join(Thread *thread) {
  pthread_join(*thread, NULL);
}

#endif

/* Fails to compile if the condition is false. */
#define SAME(name, condition) typedef char name[(condition) ? 1 : -1]
SAME(ok, UNET_OK == FJAGE_OK);
SAME(timeout, UNET_ERR_TIMEOUT == FJAGE_ERR_TIMEOUT);
SAME(closed, UNET_ERR_CLOSED == FJAGE_ERR_CLOSED);
SAME(non_blocking, UnetSocket_NON_BLOCKING == Gateway_NON_BLOCKING);
SAME(blocking, UnetSocket_BLOCKING == Gateway_BLOCKING);
SAME(protocols, Protocol_DATA == 0 && Protocol_USER == 32 && Protocol_MAX == 63);

static int checks = 0;
static int failures = 0;

#define CHECK(condition)                                                                           \
  do {                                                                                             \
    checks++;                                                                                      \
    if (!(condition)) {                                                                            \
      failures++;                                                                                  \
      printf("  FAILED %s:%d: %s\n", __FILE__, __LINE__, #condition);                              \
    }                                                                                              \
  } while (0)

static int32_t port;
static UnetSocket *a;
static UnetSocket *b;
static int32_t addressA;
static int32_t addressB;
static int err;

static void open_sockets(void) {
  a = new_UnetSocket("localhost", port, NULL, &err);
  b = new_UnetSocket("localhost", port + 1, NULL, &err);
  if (a == NULL || b == NULL) {
    printf("cannot connect to the simulation\n");
    exit(1);
  }
  addressA = UnetSocket_getLocalAddress(a, &err);
  addressB = UnetSocket_getLocalAddress(b, &err);
  err = 12345;
}

static void close_sockets(void) {
  unet_free(a);
  unet_free(b);
}

static bool send_text(UnetSocket *sock, const char *text, int32_t to, int32_t protocol) {
  return UnetSocket_sendTo(sock, (const uint8_t *)text, strlen(text), to, protocol, &err);
}

static bool carries(const DatagramNtf *ntf, const char *text) {
  return ntf->data.length == strlen(text) && memcmp(ntf->data.data, text, strlen(text)) == 0;
}

/* Receives a datagram and checks its sender and text. Returns its protocol, or -1. */
static int32_t expect_datagram(UnetSocket *sock, int32_t from, const char *text) {
  UnetSocket_setTimeout(sock, 10000);
  DatagramNtf *ntf = UnetSocket_receive(sock, &err);
  CHECK(ntf != NULL);
  if (ntf == NULL) return -1;
  CHECK(ntf->from == from);
  CHECK(carries(ntf, text));
  int32_t protocol = ntf->protocol;
  unet_free(ntf);
  return protocol;
}

static bool same_text(char *taken, const char *expected) {
  bool same = expected == NULL ? taken == NULL : taken != NULL && strcmp(taken, expected) == 0;
  unet_free(taken);
  return same;
}

static void opens_and_closes(void) {
  CHECK(!UnetSocket_isClosed(a));
  UnetSocket_close(a);
  CHECK(UnetSocket_isClosed(a));
  UnetSocket_close(a);
  CHECK(!send_text(a, "x", addressB, Protocol_USER));
  CHECK(err == UNET_ERR_CLOSED);
  err = UNET_OK;
  CHECK(UnetSocket_receive(a, &err) == NULL);
  CHECK(err == UNET_ERR_CLOSED);
  err = UNET_OK;
  CHECK(UnetSocket_host(a, "B", &err) == -1);
  CHECK(err == UNET_ERR_CLOSED);
  CHECK(UnetSocket_sendTo(a, (const uint8_t *)"x", 1, addressB, Protocol_USER, NULL) == false);
}

static void closes_with_its_gateway(void) {
  Gateway_close(UnetSocket_getGateway(a));
  CHECK(UnetSocket_isClosed(a));
  err = UNET_OK;
  CHECK(UnetSocket_receive(a, &err) == NULL);
  CHECK(err == UNET_ERR_CLOSED);
}

static void reports_a_node_that_cannot_be_reached(void) {
  err = UNET_OK;
  CHECK(new_UnetSocket("localhost", 1, NULL, &err) == NULL);
  CHECK(err == UNET_ERR_CONNECTION_FAILED);
  CHECK(new_UnetSocket("localhost", 1, NULL, NULL) == NULL);
}

static void binds_and_unbinds(void) {
  CHECK(!UnetSocket_isBound(a));
  CHECK(UnetSocket_getLocalProtocol(a) == -1);
  CHECK(UnetSocket_bind(a, Protocol_USER));
  CHECK(UnetSocket_isBound(a));
  CHECK(UnetSocket_getLocalProtocol(a) == Protocol_USER);
  CHECK(UnetSocket_bind(a, Protocol_DATA));
  CHECK(!UnetSocket_bind(a, Protocol_DATA + 1));
  CHECK(!UnetSocket_bind(a, Protocol_MAX + 1));
  CHECK(UnetSocket_getLocalProtocol(a) == Protocol_DATA);
  UnetSocket_unbind(a);
  CHECK(!UnetSocket_isBound(a));
}

static void connects_and_disconnects(void) {
  CHECK(!UnetSocket_isConnected(a));
  CHECK(UnetSocket_getRemoteAddress(a) == -1);
  CHECK(UnetSocket_getRemoteProtocol(a) == Protocol_DATA);
  CHECK(UnetSocket_connect(a, addressB, Protocol_USER));
  CHECK(UnetSocket_isConnected(a));
  CHECK(UnetSocket_getRemoteAddress(a) == addressB);
  CHECK(UnetSocket_getRemoteProtocol(a) == Protocol_USER);
  CHECK(!UnetSocket_connect(a, -1, Protocol_USER));
  CHECK(!UnetSocket_connect(a, addressB, Protocol_USER - 1));
  CHECK(UnetSocket_getRemoteAddress(a) == addressB);
  UnetSocket_disconnect(a);
  CHECK(!UnetSocket_isConnected(a));
  CHECK(UnetSocket_getRemoteProtocol(a) == Protocol_DATA);
}

static void keeps_attributes(void) {
  CHECK(UnetSocket_getTimeout(a) == -1);
  UnetSocket_setTimeout(a, 250);
  CHECK(UnetSocket_getTimeout(a) == 250);
  CHECK(UnetSocket_getRequestTimeout(a) == 5000);
  UnetSocket_setRequestTimeout(a, 1000);
  CHECK(UnetSocket_getRequestTimeout(a) == 1000);
  CHECK(UnetSocket_getSendMode(a) == UnetSocket_SEMI_BLOCKING);
  UnetSocket_setSendMode(a, UnetSocket_BLOCKING);
  CHECK(UnetSocket_getSendMode(a) == UnetSocket_BLOCKING);
  CHECK(isnan(UnetSocket_getTtl(a)));
  UnetSocket_setTtl(a, 30);
  CHECK(UnetSocket_getTtl(a) == 30);
  UnetSocket_setTtl(a, NAN);
  CHECK(isnan(UnetSocket_getTtl(a)));
  CHECK(UnetSocket_getPriority(a) == Priority_NORMAL);
  UnetSocket_setPriority(a, Priority_HIGH);
  CHECK(UnetSocket_getPriority(a) == Priority_HIGH);
  CHECK(UnetSocket_getRobustness(a) == Robustness_NORMAL);
  UnetSocket_setRobustness(a, Robustness_ROBUST);
  CHECK(UnetSocket_getRobustness(a) == Robustness_ROBUST);
  CHECK(!UnetSocket_getReliability(a).isSet);
  UnetSocket_setReliability(a, SomeBool(false));
  CHECK(UnetSocket_getReliability(a).isSet && !UnetSocket_getReliability(a).value);
  UnetSocket_setReliability(a, SomeBool(true));
  CHECK(UnetSocket_getReliability(a).isSet && UnetSocket_getReliability(a).value);
  CHECK(same_text(UnetSocket_getRoute(a), NULL));
  UnetSocket_setRoute(a, "r1");
  CHECK(same_text(UnetSocket_getRoute(a), "r1"));
  CHECK(same_text(UnetSocket_getMimeType(a), NULL));
  UnetSocket_setMimeType(a, MimeType_TEXT);
  CHECK(same_text(UnetSocket_getMimeType(a), MimeType_TEXT));
  CHECK(same_text(UnetSocket_getMessageClass(a), NULL));
  UnetSocket_setMessageClass(a, "org.example.Msg");
  CHECK(same_text(UnetSocket_getMessageClass(a), "org.example.Msg"));
  CHECK(same_text(UnetSocket_getRemoteRecipient(a), NULL));
  UnetSocket_setRemoteRecipient(a, "shell");
  CHECK(same_text(UnetSocket_getRemoteRecipient(a), "shell"));
  CHECK(same_text(UnetSocket_getMailbox(a), NULL));
  UnetSocket_setMailbox(a, "box");
  CHECK(same_text(UnetSocket_getMailbox(a), "box"));
  UnetSocket_setMailbox(a, NULL);
  CHECK(same_text(UnetSocket_getMailbox(a), NULL));

  AgentID *phy = UnetSocket_agent(a, "phy");
  UnetSocket_setServiceProvider(a, phy);
  AgentID *provider = UnetSocket_getServiceProvider(a, &err);
  CHECK(provider != NULL && strcmp(AgentID_getName(provider), "phy") == 0);
  unet_free(provider);
  UnetSocket_setServiceProvider(a, NULL);
  provider = UnetSocket_getServiceProvider(a, &err);
  CHECK(provider != NULL && strcmp(AgentID_getName(provider), "phy") != 0);
  unet_free(provider);
  unet_free(phy);
}

static void looks_up_nodes_and_agents(void) {
  CHECK(addressA >= 0 && addressB >= 0 && addressA != addressB);
  CHECK(UnetSocket_host(a, "B", &err) == addressB);
  CHECK(UnetSocket_host(b, "A", NULL) == addressA);
  AgentID *phy = UnetSocket_agentForService(a, Services_PHYSICAL, &err);
  CHECK(phy != NULL && strcmp(AgentID_getName(phy), "phy") == 0);
  unet_free(phy);
  err = 12345;
  CHECK(UnetSocket_agentForService(a, "org.example.NoSuchService", &err) == NULL);
  CHECK(err == UNET_OK);
  size_t count = 0;
  AgentID **providers = UnetSocket_agentsForService(a, Services_DATAGRAM, &count, &err);
  CHECK(count > 1);
  bool found = false;
  for (size_t i = 0; i < count; i++) found = found || strcmp(AgentID_getName(providers[i]), "phy") == 0;
  CHECK(found);
  unet_free(providers);
  count = 99;
  providers = UnetSocket_agentsForService(a, "org.example.NoSuchService", &count, &err);
  CHECK(count == 0);
  unet_free(providers);
  CHECK(UnetSocket_getGateway(a) != NULL && UnetSocket_getGateway(a) == UnetSocket_getGateway(a));
}

static void refuses_what_cannot_be_sent(void) {
  err = 12345;
  CHECK(!UnetSocket_send(a, (const uint8_t *)"x", 1, &err));
  CHECK(err == UNET_OK);
  CHECK(!send_text(a, "x", -1, Protocol_USER));
  CHECK(!send_text(a, "x", addressB, Protocol_USER - 1));
  CHECK(!send_text(a, "x", addressB, Protocol_MAX + 1));
  UnetSocket_setMailbox(a, "box");
  CHECK(!send_text(a, "x", addressB, Protocol_USER));
  UnetSocket_setMailbox(a, NULL);
  static uint8_t tooLong[100000];
  AgentID *phy = UnetSocket_agent(a, "phy");
  UnetSocket_setServiceProvider(a, phy);
  unet_free(phy);
  CHECK(!UnetSocket_sendTo(a, tooLong, sizeof(tooLong), addressB, Protocol_USER, &err));
  CHECK(err == UNET_OK);
}

static void refuses_data_that_is_missing(void) {
  UnetSocket_connect(a, addressB, Protocol_USER);
  CHECK(!UnetSocket_send(a, NULL, 10, &err));
  CHECK(err == UNET_ERR_INVALID_ARGUMENT);
  CHECK(!UnetSocket_sendTo(a, NULL, 10, addressB, Protocol_USER, &err));
  CHECK(err == UNET_ERR_INVALID_ARGUMENT);
  CHECK(UnetSocket_bind(b, Protocol_USER));
  CHECK(UnetSocket_sendTo(a, NULL, 0, addressB, Protocol_USER, &err));
  CHECK(err == UNET_OK);
  CHECK(expect_datagram(b, addressA, "") == Protocol_USER);
}

static void reports_an_agent_that_does_not_answer(void) {
  UnetSocket_setRequestTimeout(a, 500);
  AgentID *nobody = UnetSocket_agent(a, "no-such-agent");
  UnetSocket_setServiceProvider(a, nobody);
  unet_free(nobody);
  double start = seconds();
  CHECK(!send_text(a, "x", addressB, Protocol_USER));
  CHECK(err == UNET_ERR_TIMEOUT);
  CHECK(seconds() - start < 3);
}

static void sends_and_receives(void) {
  CHECK(UnetSocket_bind(b, Protocol_USER));
  CHECK(send_text(a, "to an address", addressB, Protocol_USER));
  CHECK(err == UNET_OK);
  CHECK(expect_datagram(b, addressA, "to an address") == Protocol_USER);
  CHECK(UnetSocket_connect(a, addressB, Protocol_USER));
  CHECK(UnetSocket_send(a, (const uint8_t *)"connected", 9, &err));
  CHECK(expect_datagram(b, addressA, "connected") == Protocol_USER);
}

static void receives_only_the_bound_protocol(void) {
  CHECK(UnetSocket_bind(b, Protocol_USER + 1));
  CHECK(send_text(a, "other", addressB, Protocol_USER));
  CHECK(send_text(a, "bound", addressB, Protocol_USER + 1));
  CHECK(expect_datagram(b, addressA, "bound") == Protocol_USER + 1);
  UnetSocket_setTimeout(b, 0);
  err = 12345;
  CHECK(UnetSocket_receive(b, &err) == NULL);
  CHECK(err == UNET_OK);
}

static void receives_any_protocol_when_unbound(void) {
  CHECK(send_text(a, "data", addressB, Protocol_DATA));
  CHECK(expect_datagram(b, addressA, "data") == Protocol_DATA);
  CHECK(send_text(a, "user", addressB, Protocol_USER + 2));
  CHECK(expect_datagram(b, addressA, "user") == Protocol_USER + 2);
}

static void stops_waiting_at_the_timeout(void) {
  UnetSocket_bind(a, Protocol_USER);
  UnetSocket_setTimeout(a, 0);
  double start = seconds();
  CHECK(UnetSocket_receive(a, &err) == NULL);
  CHECK(seconds() - start < 0.3);
  UnetSocket_setTimeout(a, 500);
  start = seconds();
  CHECK(UnetSocket_receive(a, &err) == NULL);
  CHECK(err == UNET_OK);
  CHECK(seconds() - start >= 0.45);
  CHECK(seconds() - start < 3);
}

static void receives_a_waiting_datagram_without_a_timeout(void) {
  CHECK(UnetSocket_bind(a, Protocol_USER));
  CHECK(send_text(b, "other", addressA, Protocol_USER + 1));
  CHECK(send_text(b, "wanted", addressA, Protocol_USER));
  sleep_ms(8000);
  UnetSocket_setTimeout(a, 0);
  DatagramNtf *ntf = UnetSocket_receive(a, &err);
  CHECK(ntf != NULL && carries(ntf, "wanted"));
  unet_free(ntf);
  CHECK(UnetSocket_receive(a, &err) == NULL);
}

static double waited;

static void receive_nothing(void *sock) {
  double start = seconds();
  DatagramNtf *ntf = UnetSocket_receive((UnetSocket *)sock, NULL);
  waited = ntf == NULL ? seconds() - start : -1;
  unet_free(ntf);
}

static void cancels_a_receive(void) {
  UnetSocket_cancel(a);
  Thread receiver;
  thread_start(&receiver, receive_nothing, a);
  sleep_ms(500);
  UnetSocket_cancel(a);
  thread_join(&receiver);
  CHECK(waited >= 0.4);
  CHECK(waited < 5);
  UnetSocket_setTimeout(a, 0);
  CHECK(UnetSocket_receive(a, &err) == NULL);
}

static void sends_in_each_mode(void) {
  CHECK(UnetSocket_bind(b, Protocol_USER));
  UnetSocket_setSendMode(a, UnetSocket_NON_BLOCKING);
  CHECK(send_text(a, "non-blocking", addressB, Protocol_USER));
  expect_datagram(b, addressA, "non-blocking");
  UnetSocket_setSendMode(a, UnetSocket_SEMI_BLOCKING);
  double start = seconds();
  CHECK(send_text(a, "semi-blocking", addressB, Protocol_USER));
  double accepted = seconds() - start;
  expect_datagram(b, addressA, "semi-blocking");
  UnetSocket_setSendMode(a, UnetSocket_BLOCKING);
  start = seconds();
  CHECK(send_text(a, "blocking", addressB, Protocol_USER));
  double transmitted = seconds() - start;
  expect_datagram(b, addressA, "blocking");
  CHECK(transmitted >= 0.3);
  CHECK(transmitted > accepted);
}

static void sends_through_its_own_node(void) {
  CHECK(UnetSocket_bind(b, Protocol_USER));
  AgentID *provider = UnetSocket_agentForService(b, Services_LINK, &err);
  UnetSocket_setServiceProvider(a, provider);
  unet_free(provider);
  CHECK(send_text(a, "own node", addressB, Protocol_USER));
  expect_datagram(b, addressA, "own node");
}

static void waits_for_a_frame_that_the_modem_transmits(void) {
  CHECK(UnetSocket_bind(b, Protocol_USER));
  AgentID *phy = UnetSocket_agentForService(a, Services_PHYSICAL, &err);
  UnetSocket_setServiceProvider(a, phy);
  unet_free(phy);
  UnetSocket_setSendMode(a, UnetSocket_BLOCKING);
  CHECK(send_text(a, "frame", addressB, Protocol_USER));
  expect_datagram(b, addressA, "frame");
}

static void sends_a_request_that_the_caller_builds(void) {
  CHECK(UnetSocket_bind(b, Protocol_USER));
  DatagramReq *datagram =
      new_DatagramReq(.data = Bytes((const uint8_t *)"built", 5), .to = addressB, .protocol = Protocol_USER);
  CHECK(UnetSocket_sendRequest(a, datagram, &err));
  CHECK(datagram->messageID != NULL);
  expect_datagram(b, addressA, "built");

  AgentID *phy = UnetSocket_agentForService(a, Services_PHYSICAL, &err);
  AgentID *nobody = UnetSocket_agent(a, "nobody");
  UnetSocket_setServiceProvider(a, nobody);
  UnetSocket_setSendMode(a, UnetSocket_BLOCKING);
  TxFrameReq *frame = new_TxFrameReq(.data = Bytes((const uint8_t *)"frame", 5), .to = addressB,
                                     .protocol = Protocol_USER, .recipient = phy);
  CHECK(UnetSocket_sendRequest(a, frame, &err));
  expect_datagram(b, addressA, "frame");
  unet_free(nobody);
  unet_free(phy);

  CHECK(!UnetSocket_sendRequest(a, new_DatagramReq(.to = addressB, .protocol = Protocol_USER - 1), &err));
  CHECK(err == UNET_OK);
  CHECK(!UnetSocket_sendRequest(a, new_AddressResolutionReq(), &err));
  CHECK(err == UNET_OK);
}

static void delivers_reliably(void) {
  CHECK(UnetSocket_bind(b, Protocol_USER));
  UnetSocket_setReliability(a, SomeBool(true));
  CHECK(send_text(a, "reliable", addressB, Protocol_USER));
  expect_datagram(b, addressA, "reliable");
  int32_t nobody = 1;
  while (nobody == addressA || nobody == addressB) nobody++;
  CHECK(!send_text(a, "lost", nobody, Protocol_USER));
  CHECK(err == UNET_OK);
}

static void sends_a_remote_message(void) {
  AgentID *remote = UnetSocket_agentForService(b, Services_REMOTE, &err);
  Gateway *gw = UnetSocket_getGateway(b);
  CHECK(remote != NULL && Gateway_subscribe(gw, remote));
  UnetSocket_setMimeType(a, MimeType_TEXT);
  CHECK(send_text(a, "remote", addressB, Protocol_DATA));
  RemoteMessageNtf *ntf = Gateway_receiveByType(gw, RemoteMessageNtf, 10000, &err);
  CHECK(ntf != NULL);
  if (ntf != NULL) {
    CHECK(ntf->data.length == 6 && memcmp(ntf->data.data, "remote", 6) == 0);
    CHECK(strcmp(ntf->mimeType, MimeType_TEXT) == 0);
    CHECK(ntf->from == addressA);
  }
  unet_free(ntf);
  unet_free(remote);
}

static void reads_and_sets_parameters(void) {
  AgentID *phy = UnetSocket_agent(a, "phy");
  int32_t mtu = 0;
  CHECK(AgentID_getInt(phy, "MTU", &mtu, &err) && mtu > 0);
  Map *all = AgentID_getAll(phy, &err);
  CHECK(all != NULL && Map_size(all) > 5);
  unet_free(all);
  all = AgentID_getAllIndexed(phy, 1, &err);
  CHECK(all != NULL && Map_size(all) > 0);
  unet_free(all);
  double before = 0, after = 0, read = 0;
  CHECK(AgentID_getIndexedDouble(phy, "powerLevel", 1, &before, &err));
  CHECK(AgentID_setIndexedDouble(phy, "powerLevel", 1, before - 1, &after, &err));
  CHECK(after == before - 1);
  CHECK(AgentID_getIndexedDouble(phy, "powerLevel", 1, &read, &err) && read == before - 1);
  CHECK(AgentID_setIndexedDouble(phy, "powerLevel", 1, before, NULL, &err));
  err = UNET_OK;
  CHECK(!AgentID_getInt(phy, "noSuchParameter", &mtu, &err));
  CHECK(err == UNET_ERR_PARAM_UNAVAILABLE);
  unet_free(phy);
}

static void carries_a_list_of_numbers(void) {
  UnetSocket *other = new_UnetSocket("localhost", port, NULL, &err);
  Gateway *gw = UnetSocket_getGateway(other);
  AgentID *topic = Gateway_topic(gw, "unetsocket-test");
  CHECK(Gateway_subscribe(gw, topic));
  double place[] = {1.5, 2.5, 3.5};
  PeerLocationNtf *sent = new_PeerLocationNtf(.recipient = topic, .location = Doubles(place, 3));
  /* The node takes up the subscription a little after the call, so the message is sent again
     until it arrives. */
  PeerLocationNtf *ntf = NULL;
  for (int attempt = 0; attempt < 20 && ntf == NULL; attempt++) {
    Gateway_send(UnetSocket_getGateway(a), sent);
    ntf = Gateway_receiveByType(gw, PeerLocationNtf, 500, &err);
  }
  CHECK(ntf != NULL);
  if (ntf != NULL) {
    CHECK(ntf->location.length == 3 && memcmp(ntf->location.data, place, sizeof(place)) == 0);
  }
  unet_free(ntf);
  unet_free(topic);
  unet_free(other);
}

static void reads_and_sets_an_enum_parameter(void) {
  AgentID *link = UnetSocket_agent(a, "uwlink");
  char *status = AgentID_getIndexedString(link, "status", addressB, &err);
  CHECK(status != NULL && err == UNET_OK);
  unet_free(status);
  CHECK(AgentID_setIndexedString(link, "status", addressB, "DOWN", &err));
  CHECK(same_text(AgentID_getIndexedString(link, "status", addressB, &err), "DOWN"));
  CHECK(AgentID_setIndexedString(link, "status", addressB, "UP", &err));
  CHECK(same_text(AgentID_getIndexedString(link, "status", addressB, &err), "UP"));
  unet_free(link);
}

static void transmits_and_records_signals(void) {
  AgentID *bb = UnetSocket_agentForService(a, Services_BASEBAND, &err);
  AgentID *bbB = UnetSocket_agentForService(b, Services_BASEBAND, &err);
  Gateway_subscribe(UnetSocket_getGateway(b), bbB);
  double fc = 0;
  CHECK(AgentID_getDouble(bb, "carrierFrequency", &fc, &err) && fc > 0);

  enum { SAMPLES = 1000 };
  static float samples[2 * SAMPLES];
  for (int i = 0; i < SAMPLES; i++) {
    samples[2 * i] = cosf(0.1f * (float)i);
    samples[2 * i + 1] = sinf(0.1f * (float)i);
  }
  TxBasebandSignalReq *tx = new_TxBasebandSignalReq();
  CHECK(!TxBasebandSignalReq_setSignal(tx, ComplexFloats(samples, SAMPLES), 0));
  CHECK(!TxBasebandSignalReq_setSignal(tx, Floats(samples, SAMPLES), (float)fc));
  CHECK(tx->signal.length == 0);
  CHECK(TxBasebandSignalReq_setSignal(tx, ComplexFloats(samples, SAMPLES), (float)fc));
  Message *rsp = AgentID_request(bb, Message, tx, 5000, &err);
  CHECK(rsp != NULL && rsp->perf == Performative_AGREE);
  unet_free(rsp);
  RxBasebandSignalNtf *ntf =
      Gateway_receiveByType(UnetSocket_getGateway(b), RxBasebandSignalNtf, 10000, &err);
  CHECK(ntf != NULL);
  if (ntf != NULL) {
    CHECK(ntf->fc == (float)fc);
    CHECK(ntf->signal.isComplex && ntf->signal.length >= SAMPLES);
  }
  unet_free(ntf);

  RecordBasebandSignalReq *rec = new_RecordBasebandSignalReq(.recLength = SomeInt(256));
  rsp = AgentID_request(bb, Message, rec, 5000, &err);
  CHECK(rsp != NULL && rsp->perf == Performative_AGREE);
  unet_free(rsp);
  ntf = Gateway_receiveReply(UnetSocket_getGateway(a), RxBasebandSignalNtf, rec->messageID, 10000,
                             &err);
  CHECK(ntf != NULL && ntf->signal.isComplex && ntf->signal.length == 256);
  unet_free(ntf);
  unet_free(bb);
  unet_free(bbB);
}

static void starts_messages_with_the_defaults_of_their_class(void) {
  DatagramReq *req = new_DatagramReq(.to = 31);
  CHECK(req->to == 31);
  CHECK(req->priority == Priority_NORMAL && req->robustness == Robustness_NORMAL);
  CHECK(isnan(req->ttl) && !req->reliability.isSet && req->data.length == 0);
  CHECK(strcmp(new_RemoteTextReq()->mimeType, MimeType_CHAT) == 0);
  CHECK(strcmp(new_RemoteMessageReq()->mimeType, MimeType_BIN) == 0);
  CHECK(new_EditRouteReq()->op == RouteInfoOperation_UNSET);
}

#define RUN(test)                                                                                  \
  do {                                                                                             \
    int before = failures;                                                                         \
    open_sockets();                                                                                \
    test();                                                                                        \
    close_sockets();                                                                               \
    printf("%s %s\n", failures == before ? "ok    " : "FAILED", #test);                            \
    fflush(stdout);                                                                                \
  } while (0)

int main(void) {
  const char *text = getenv("UNET_TEST_PORT");
  if (text == NULL) {
    printf("skipped: UNET_TEST_PORT is not set\n");
    return 0;
  }
  port = atoi(text);
  RUN(opens_and_closes);
  RUN(closes_with_its_gateway);
  RUN(reports_a_node_that_cannot_be_reached);
  RUN(binds_and_unbinds);
  RUN(connects_and_disconnects);
  RUN(keeps_attributes);
  RUN(looks_up_nodes_and_agents);
  RUN(refuses_what_cannot_be_sent);
  RUN(refuses_data_that_is_missing);
  RUN(reports_an_agent_that_does_not_answer);
  RUN(sends_and_receives);
  RUN(receives_only_the_bound_protocol);
  RUN(receives_any_protocol_when_unbound);
  RUN(stops_waiting_at_the_timeout);
  RUN(receives_a_waiting_datagram_without_a_timeout);
  RUN(cancels_a_receive);
  RUN(sends_in_each_mode);
  RUN(sends_through_its_own_node);
  RUN(waits_for_a_frame_that_the_modem_transmits);
  RUN(sends_a_request_that_the_caller_builds);
  RUN(delivers_reliably);
  RUN(sends_a_remote_message);
  RUN(reads_and_sets_parameters);
  RUN(carries_a_list_of_numbers);
  RUN(reads_and_sets_an_enum_parameter);
  RUN(transmits_and_records_signals);
  RUN(starts_messages_with_the_defaults_of_their_class);
  printf("%d checks, %d failed\n", checks, failures);
  return failures == 0 ? 0 : 1;
}
