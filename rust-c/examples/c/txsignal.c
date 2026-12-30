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

#include "support.h"
#include <stdio.h>
#include <unetsocket.h>

int main(int argc, char **argv) {
  check_arguments(argc, 2, 2, "txsignal <host> <port> < samples.txt");
  const char *host = argv[1];
  int port = whole_number(argv[2]);

  /* The signal is a FloatArray, which is complex or real. ComplexFloats() and Floats() make one
     from samples, as read_signal() in support.c does. */
  FloatArray signal = read_signal();

  UnetSocket *sock = new_UnetSocket(host, port, NULL, NULL);
  if (sock == NULL) fail("cannot connect to the node");

  /* Signals are handled by the agent that provides the baseband service. */
  int err;
  AgentID *bb = UnetSocket_agentForService(sock, Services_BASEBAND, &err);
  check(err);
  if (bb == NULL) fail("the node has no baseband service");

  /* A complex signal needs a carrier frequency, and a real one must have 0.
     TxBasebandSignalReq_setSignal() returns false if the signal and the frequency do not agree. */
  double fc = 0;
  if (signal.isComplex && !AgentID_getDouble(bb, "carrierFrequency", &fc, &err))
    fail("the node does not report its carrier frequency");
  TxBasebandSignalReq *req = new_TxBasebandSignalReq();
  if (!TxBasebandSignalReq_setSignal(req, signal, (float)fc))
    fail("the signal and the carrier frequency do not agree");

  /* The agent agrees if it can transmit the signal. */
  Message *rsp = AgentID_request(bb, Message, req, 5000, &err);
  check(err);
  if (rsp != NULL && rsp->perf == Performative_AGREE) printf("transmitted\n");
  else printf("not transmitted\n");

  unet_free(rsp);
  unet_free(bb);
  unet_free(sock);
  return 0;
}
