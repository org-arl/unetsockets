/*
 * Prints the text messages that a node receives, until it is interrupted.
 *
 *     rx <host> <port>
 *
 * `host` and `port` are those of a node running UnetStack. Use `tx` on
 * another node to send a message.
 */

#include "support.h"
#include <stdio.h>
#include <unetsocket.h>

int main(int argc, char **argv) {
  check_arguments(argc, 2, 2, "rx <host> <port>");
  const char *host = argv[1];
  int port = whole_number(argv[2]);

  UnetSocket *sock = new_UnetSocket(host, port, NULL, NULL);
  if (sock == NULL) fail("cannot connect to the node");

  /* A bound socket receives only the datagrams of one protocol. An unbound socket receives those
     of every protocol that a socket can carry. */
  UnetSocket_bind(sock, Protocol_USER);

  /* By default UnetSocket_receive() waits until a datagram arrives. After
     UnetSocket_setTimeout(), it returns NULL when the time is up. A call that fails also returns
     NULL, and stores the reason in its last argument. */
  for (;;) {
    int err;
    DatagramNtf *ntf = UnetSocket_receive(sock, &err);
    check(err);
    if (ntf == NULL) break;

    /* The data is an array of bytes, with its length. */
    printf("from node %d: %.*s\n", ntf->from, (int)ntf->data.length, (const char *)ntf->data.data);
    fflush(stdout);

    /* The program releases every message that the library gives it. */
    unet_free(ntf);
  }

  unet_free(sock);
  return 0;
}
