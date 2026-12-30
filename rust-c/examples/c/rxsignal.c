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

#include "support.h"
#include <stdio.h>
#include <unetsocket.h>

int main(int argc, char **argv) {
  check_arguments(argc, 2, 3, "rxsignal <host> <port> [samples]");
  const char *host = argv[1];
  int port = whole_number(argv[2]);
  int samples = argc > 3 ? whole_number(argv[3]) : 1024;
  if (samples < 1) fail("the number of samples must be at least 1");

  UnetSocket *sock = new_UnetSocket(host, port, NULL, NULL);
  if (sock == NULL) fail("cannot connect to the node");

  /* Signals are handled by the agent that provides the baseband service. */
  int err;
  AgentID *bb = UnetSocket_agentForService(sock, Services_BASEBAND, &err);
  check(err);
  if (bb == NULL) fail("the node has no baseband service");

  /* The agent first answers the request, and sends the signal later. A message made with
     new_...() lives in this block, and is not released. */
  RecordBasebandSignalReq *req = new_RecordBasebandSignalReq(.recLength = SomeInt(samples));
  Message *rsp = AgentID_request(bb, Message, req, 5000, &err);
  check(err);
  if (rsp == NULL || rsp->perf != Performative_AGREE) fail("the node did not accept the request");
  unet_free(rsp);

  /* The signal arrives as a message in reply to the request. The socket's gateway gives access to
     messages other than datagrams. */
  Gateway *gw = UnetSocket_getGateway(sock);
  RxBasebandSignalNtf *ntf =
      Gateway_receiveReply(gw, RxBasebandSignalNtf, req->messageID, 10000, &err);
  check(err);
  if (ntf == NULL) fail("no signal arrived");
  fprintf(stderr, "carrier frequency %g Hz, sampling rate %g Hz\n", ntf->fc, ntf->fs);

  /* The signal is a FloatArray, which is complex for a baseband signal and real for a passband
     signal. In a complex signal, `data` holds the real and imaginary part of each sample in turn,
     and `length` counts the samples. */
  print_signal(ntf->signal);

  unet_free(ntf);
  unet_free(bb);
  unet_free(sock);
  return 0;
}
