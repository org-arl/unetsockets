/*
 * Transmits a signal read from standard input, one sample to a line.
 *
 *     txsignal <host> <port> < samples.txt
 *
 * `host` and `port` are those of a node running UnetStack. A line with two
 * numbers is a complex sample, as its real and imaginary part. Such a
 * signal is a baseband signal, and is transmitted at the carrier frequency
 * of the modem. A line with one number is a real sample of a passband
 * signal. `rxsignal` prints a signal in this form.
 */

#include "support.hpp"
#include <iostream>
#include <unetsocket.hpp>

using namespace unetsocket;

int main(int argc, char **argv) {
  checkArguments(argc, 2, 2, "txsignal <host> <port> < samples.txt");
  std::string host = argv[1];
  int port = wholeNumber(argv[2]);

  /* The signal is a FloatArray, made from a vector of float or of std::complex<float>, as
     readSignal() in support.cpp does. */
  FloatArray signal = readSignal();

  try {
    UnetSocket sock(host, port);

    /* Signals are handled by the agent that provides the baseband service. */
    std::optional<AgentID> bb = sock.agentForService(Services::BASEBAND);
    if (!bb) fail("the node has no baseband service");

    /* A complex signal needs a carrier frequency, and a real one must have 0. setSignal() throws
       std::invalid_argument if the signal and the frequency do not agree. */
    float fc = 0;
    if (signal.isComplex()) {
      std::optional<float> carrier = bb->get<float>("carrierFrequency");
      if (!carrier) fail("the node does not report its carrier frequency");
      fc = *carrier;
    }
    TxBasebandSignalReq req;
    setSignal(req, signal, fc);

    /* The agent agrees if it can transmit the signal. */
    std::optional<Message> rsp = bb->request<Message>(req, 5000);
    if (rsp && rsp->perf == Performative::AGREE) std::cout << "transmitted" << std::endl;
    else std::cout << "not transmitted" << std::endl;
  } catch (const std::exception &e) {
    fail(e.what());
  }
  return 0;
}
