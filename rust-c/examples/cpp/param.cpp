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

#include "support.hpp"
#include <iostream>
#include <unetsocket.hpp>

using namespace unetsocket;

int main(int argc, char **argv) {
  checkArguments(argc, 3, 5, "param <host> <port> <agent> [name [value]]");
  std::string host = argv[1];
  int port = wholeNumber(argv[2]);
  auto [agentName, index] = agentAndIndex(argv[3]);

  try {
    UnetSocket sock(host, port);
    AgentID agent = sock.agent(agentName);

    if (argc == 6) {
      /* set() takes a value of any type that a parameter can have, such as
         agent.set("powerLevel", -10.0, 1). setFromText() in support.cpp calls it with the type
         that fits the text. */
      if (!setFromText(agent, argv[4], index, argv[5]))
        fail(std::string(argv[4]) + " was not changed");
    }

    /* All the parameters at once come as a map. Its keys are the names the agent reports, such as
       org.arl.unet.phy.PhysicalParam.MTU. A getter on the map also accepts the short name. */
    Map all = agent.getAll(index);
    if (argc == 4) {
      for (const std::string &name : all.keys()) printValue(all, name);
    } else {
      if (!all.contains(argv[4])) fail("the agent has no such parameter");
      printValue(all, argv[4]);
    }
  } catch (const std::exception &e) {
    fail(e.what());
  }
  return 0;
}
