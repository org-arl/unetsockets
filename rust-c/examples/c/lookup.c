/*
 * Prints the name and address of a node, the addresses of other nodes by
 * name, and the agents that provide some of the services.
 *
 *     lookup <host> <port> [node]...
 *
 * `host` and `port` are those of a node running UnetStack. Each `node` is
 * the name of a node to look up, such as B.
 */

#include "support.h"
#include <stdio.h>
#include <unetsocket.h>

int main(int argc, char **argv) {
  check_arguments(argc, 2, argc, "lookup <host> <port> [node]...");
  const char *host = argv[1];
  int port = whole_number(argv[2]);

  UnetSocket *sock = new_UnetSocket(host, port, NULL, NULL);
  if (sock == NULL) fail("cannot connect to the node");

  /* The address of the node that the socket is connected to, or -1 if it is not known. A call
     that fails stores the reason in its last argument, which check() in support.c reports. */
  int err;
  int32_t address = UnetSocket_getLocalAddress(sock, &err);
  check(err);
  if (address >= 0) printf("this node has address %d\n", address);
  else printf("this node has no address\n");

  /* The name of the node is a parameter of the agent that provides the node information service.
     There is one getter for each type of parameter, and this one is text. */
  AgentID *node = UnetSocket_agentForService(sock, Services_NODE_INFO, &err);
  check(err);
  if (node != NULL) {
    char *name = AgentID_getString(node, "nodeName", &err);
    check(err);
    if (name != NULL) printf("this node has the name %s\n", name);
    unet_free(name);
  }
  unet_free(node);

  /* The address of another node, by its name. */
  for (int i = 3; i < argc; i++) {
    address = UnetSocket_host(sock, argv[i], &err);
    check(err);
    if (address >= 0) printf("node %s has address %d\n", argv[i], address);
    else printf("node %s is not known\n", argv[i]);
  }

  /* One agent that provides a service, or NULL if there is none. */
  AgentID *phy = UnetSocket_agentForService(sock, Services_PHYSICAL, &err);
  check(err);
  if (phy != NULL) printf("the physical service is provided by %s\n", AgentID_getName(phy));
  else printf("no agent provides the physical service\n");
  unet_free(phy);

  /* All the agents that provide a service. One unet_free() releases the array and its agents. */
  size_t count = 0;
  AgentID **agents = UnetSocket_agentsForService(sock, Services_DATAGRAM, &count, &err);
  check(err);
  for (size_t i = 0; i < count; i++)
    printf("the datagram service is provided by %s\n", AgentID_getName(agents[i]));
  unet_free(agents);

  /* An agent by its name. This does not check that the agent exists. */
  AgentID *agent = UnetSocket_agent(sock, "phy");
  printf("the agent phy has the name %s\n", AgentID_getName(agent));
  unet_free(agent);

  unet_free(sock);
  return 0;
}
