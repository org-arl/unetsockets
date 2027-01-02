/*
 * Sends a text message to a node.
 *
 *     tx <host> <port> <node> <text>
 *
 * `host` and `port` are those of a node running UnetStack. `node` is the
 * node to send to, given by its name, such as B, or its address, such as 31.
 */

#include "support.h"
#include <stdio.h>
#include <string.h>
#include <unetsocket.h>

int main(int argc, char **argv) {
  check_arguments(argc, 4, 4, "tx <host> <port> <node> <text>");
  const char *host = argv[1];
  int port = whole_number(argv[2]);
  const char *node = argv[3];
  const char *text = argv[4];

  UnetSocket *sock = new_UnetSocket(host, port, NULL, NULL);
  if (sock == NULL) fail("cannot connect to the node");

  /* UnetSocket_host() asks for the address of a node by its name, and gives -1 if the name is
     not known. A call that fails stores the reason in its last argument, which check() in
     support.c reports. */
  int err;
  int32_t address;
  if (!address_from_text(node, &address)) {
    address = UnetSocket_host(sock, node, &err);
    check(err);
    if (address < 0) fail("the node is not known");
  }

  /* UnetSocket_sendTo() returns true once the node has accepted the datagram. After
     UnetSocket_setReliability(sock, SomeBool(true)), it waits until the datagram is delivered. */
  const uint8_t *data = (const uint8_t *)text;
  bool sent = UnetSocket_sendTo(sock, data, strlen(text), address, Protocol_USER, &err);
  check(err);
  if (sent) printf("sent to node %d\n", address);
  else printf("not sent\n");

  /* unet_free() closes the socket and releases it. */
  unet_free(sock);
  return 0;
}
