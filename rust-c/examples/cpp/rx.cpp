/*
 * Prints the text messages that a node receives, until it is interrupted.
 *
 *     rx <host> <port>
 *
 * `host` and `port` are those of a node running UnetStack. Use `tx` on
 * another node to send a message.
 */

#include "support.hpp"
#include <cstdlib>
#include <iostream>
#include <unetsocket.hpp>

using namespace unetsocket;

int main(int argc, char **argv) {
  checkArguments(argc, 2, 2, "rx <host> <port>");
  std::string host = argv[1];
  int port = std::atoi(argv[2]);

  try {
    UnetSocket sock(host, port);

    /* A bound socket receives only the datagrams of one protocol. An unbound socket receives
       those of every protocol that a socket can carry. */
    sock.bind(Protocol::USER);

    /* By default receive() waits until a datagram arrives. After setTimeout(), it gives nothing
       when the time is up. */
    while (std::optional<DatagramNtf> ntf = sock.receive()) {
      /* The data is a vector of bytes, or nothing if the datagram is empty. */
      std::string text;
      if (ntf->data) text.assign(ntf->data->begin(), ntf->data->end());
      std::cout << "from node " << ntf->from << ": " << text << std::endl;
    }
  } catch (const Error &e) {
    fail(e.what());
  }
  return 0;
}
