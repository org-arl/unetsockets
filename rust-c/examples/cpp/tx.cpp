/*
 * Sends a text message to a node.
 *
 *     tx <host> <port> <node> <text>
 *
 * `host` and `port` are those of a node running UnetStack. `node` is the
 * node to send to, given by its name, such as B, or its address, such as 31.
 */

#include "support.hpp"
#include <cstdlib>
#include <iostream>
#include <unetsocket.hpp>

using namespace unetsocket;

int main(int argc, char **argv) {
  checkArguments(argc, 4, 4, "tx <host> <port> <node> <text>");
  std::string host = argv[1];
  int port = std::atoi(argv[2]);
  std::string node = argv[3];
  std::string text = argv[4];

  /* A call that fails throws unetsocket::Error, here if the node cannot be reached. */
  try {
    UnetSocket sock(host, port);

    /* host() asks for the address of a node by its name, and gives nothing if the name is not
       known. */
    std::optional<int32_t> address = addressFromText(node);
    if (!address) address = sock.host(node);
    if (!address) fail("the node is not known");

    /* send() takes text or bytes, and returns true once the node has accepted the datagram. After
       sock.setReliability(true), it waits until the datagram is delivered. */
    if (sock.send(text, *address, Protocol::USER))
      std::cout << "sent to node " << *address << std::endl;
    else std::cout << "not sent" << std::endl;

    /* The socket closes when it goes out of scope. */
  } catch (const Error &e) {
    fail(e.what());
  }
  return 0;
}
