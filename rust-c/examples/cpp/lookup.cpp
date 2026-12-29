/*
 * Prints the name and address of a node, the addresses of other nodes by
 * name, and the agents that provide some of the services.
 *
 *     lookup <host> <port> [node]...
 *
 * `host` and `port` are those of a node running UnetStack. Each `node` is
 * the name of a node to look up, such as B.
 */

#include "support.hpp"
#include <cstdlib>
#include <iostream>
#include <unetsocket.hpp>

using namespace unetsocket;

int main(int argc, char **argv) {
  checkArguments(argc, 2, argc, "lookup <host> <port> [node]...");
  std::string host = argv[1];
  int port = std::atoi(argv[2]);

  try {
    UnetSocket sock(host, port);

    /* The address of the node that the socket is connected to, or -1 if it is not known. */
    int32_t address = sock.getLocalAddress();
    if (address >= 0) std::cout << "this node has address " << address << std::endl;
    else std::cout << "this node has no address" << std::endl;

    /* The name of the node is a parameter of the agent that provides the node information
       service. get() is given the type of the parameter, which here is text. */
    if (std::optional<AgentID> node = sock.agentForService(Services::NODE_INFO)) {
      if (std::optional<std::string> name = node->get<std::string>("nodeName"))
        std::cout << "this node has the name " << *name << std::endl;
    }

    /* The address of another node, by its name. */
    for (int i = 3; i < argc; i++) {
      if (std::optional<int32_t> other = sock.host(argv[i]))
        std::cout << "node " << argv[i] << " has address " << *other << std::endl;
      else std::cout << "node " << argv[i] << " is not known" << std::endl;
    }

    /* One agent that provides a service, if there is one. */
    if (std::optional<AgentID> phy = sock.agentForService(Services::PHYSICAL))
      std::cout << "the physical service is provided by " << phy->getName() << std::endl;
    else std::cout << "no agent provides the physical service" << std::endl;

    /* All the agents that provide a service. */
    for (const AgentID &agent : sock.agentsForService(Services::DATAGRAM))
      std::cout << "the datagram service is provided by " << agent.getName() << std::endl;

    /* An agent by its name. This does not check that the agent exists. */
    AgentID agent = sock.agent("phy");
    std::cout << "the agent phy has the name " << agent.getName() << std::endl;
  } catch (const Error &e) {
    fail(e.what());
  }
  return 0;
}
