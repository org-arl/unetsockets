/*
 * Reads all the parameters of an agent, reads one, or changes one.
 *
 *     param <host> <port> <agent> [name [value]]
 *
 * `host` and `port` are those of a node running UnetStack. `agent` is the
 * name of an agent, such as phy. For an indexed parameter, the index goes
 * with the agent, as in phy[1].
 *
 *     param localhost 1101 phy                        all the parameters of phy
 *     param localhost 1101 phy MTU                    one parameter
 *     param localhost 1101 phy[1] powerLevel -10      change a parameter
 */

#include "support.h"
#include <stdio.h>
#include <unetsocket.h>

int main(int argc, char **argv) {
  check_arguments(argc, 3, 5, "param <host> <port> <agent> [name [value]]");
  const char *host = argv[1];
  int port = whole_number(argv[2]);
  char agentName[64];
  int32_t index;
  agent_and_index(argv[3], agentName, &index);

  UnetSocket *sock = new_UnetSocket(host, port, NULL, NULL);
  if (sock == NULL) fail("cannot connect to the node");
  AgentID *agent = UnetSocket_agent(sock, agentName);

  if (argc == 6) {
    /* There is one setter for each type, such as AgentID_setDouble() and AgentID_setString(),
       and AgentID_setIndexedDouble() and AgentID_setIndexedString() for an indexed parameter.
       set_from_text() in support.c calls the one that fits the text. */
    if (!set_from_text(agent, argv[4], index, argv[5])) {
      fprintf(stderr, "%s was not changed\n", argv[4]);
      return 1;
    }
  }

  /* All the parameters at once come as a map. Its keys are the names the agent reports, such as
     org.arl.unet.DatagramParam.MTU. A getter on the map also accepts the short name. */
  int err;
  Map *all = index < 0 ? AgentID_getAll(agent, &err) : AgentID_getAllIndexed(agent, index, &err);
  check(err);
  if (all == NULL) fail("the agent did not answer");
  if (argc == 4) {
    for (size_t i = 0; i < Map_size(all); i++) print_value(all, Map_key(all, i));
  } else {
    fjage_FieldType type;
    if (!Map_getType(all, argv[4], &type)) fail("the agent has no such parameter");
    print_value(all, argv[4]);
  }
  unet_free(all);

  unet_free(agent);
  unet_free(sock);
  return 0;
}
