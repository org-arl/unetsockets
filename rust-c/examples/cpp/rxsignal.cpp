/*
 * Records a signal at a node and prints it, one sample to a line.
 *
 *     rxsignal <host> <port> [samples]
 *
 * `host` and `port` are those of a node running UnetStack, and `samples` is
 * the number of samples to record. The signal is a baseband signal, so each
 * sample is a complex number, printed as its real and imaginary part.
 * `txsignal` reads the same form.
 */

#include "support.hpp"
#include <iostream>
#include <unetsocket.hpp>

using namespace unetsocket;

int main(int argc, char **argv) {
  checkArguments(argc, 2, 3, "rxsignal <host> <port> [samples]");
  std::string host = argv[1];
  int port = wholeNumber(argv[2]);
  int samples = argc > 3 ? wholeNumber(argv[3]) : 1024;
  if (samples < 1) fail("the number of samples must be at least 1");

  try {
    UnetSocket sock(host, port);

    /* Signals are handled by the agent that provides the baseband service. */
    std::optional<AgentID> bb = sock.agentForService(Services::BASEBAND);
    if (!bb) fail("the node has no baseband service");

    /* The agent first answers the request, and sends the signal later. */
    RecordBasebandSignalReq req;
    req.recLength = samples;
    std::optional<Message> rsp = bb->request<Message>(req, 5000);
    if (!rsp || rsp->perf != Performative::AGREE) fail("the node did not accept the request");

    /* The signal arrives as a message in reply to the request. The socket's gateway gives access
       to messages other than datagrams. */
    std::optional<RxBasebandSignalNtf> ntf =
        sock.getGateway().receiveReply<RxBasebandSignalNtf>(req, 10000);
    if (!ntf || !ntf->signal) fail("no signal arrived");
    std::cerr << "carrier frequency " << ntf->fc << " Hz, sampling rate " << ntf->fs << " Hz"
              << std::endl;

    /* The signal is a FloatArray, which is complex for a baseband signal and real for a passband
       signal. complex() and real() give its samples as a vector. */
    printSignal(*ntf->signal);
  } catch (const std::exception &e) {
    fail(e.what());
  }
  return 0;
}
