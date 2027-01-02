/*
 * Prints the transmit power level of each channel of the modem and of its
 * baseband signals, or sets them all, much like the plvl command of the UnetStack shell.
 *
 *     plvl <host> <port> [level]
 *
 * `host` and `port` are those of a node running UnetStack, and `level` is
 * the power level to set, in dB.
 *
 *     plvl localhost 1101          print the power levels
 *     plvl localhost 1101 -6       set them all to -6 dB, and print them
 */

#include "support.hpp"
#include <iostream>
#include <unetsocket.hpp>
#include <vector>

using namespace unetsocket;

int main(int argc, char **argv) {
  checkArguments(argc, 2, 3, "plvl <host> <port> [level]");
  std::string host = argv[1];
  int port = wholeNumber(argv[2]);
  std::optional<double> level;
  if (argc > 3) level = number(argv[3]);

  try {
    UnetSocket sock(host, port);
    std::optional<AgentID> phy = sock.agentForService(Services::PHYSICAL);
    if (!phy) fail("the node has no physical service");

    /* The power level is an indexed parameter, with one value for each channel of the modem: 1 is
       the control channel and 2 the data channel. The index is the last argument of get() and
       set(). get() gives nothing past the last channel, where the parameter has no value. */
    for (int32_t channel = 1;; channel++) {
      std::optional<double> current = phy->get<double>("powerLevel", channel);
      if (!current) break;

      /* A modem may not accept the exact level asked for, so set() returns the level that the
         modem reports after the change. */
      if (level) current = phy->set("powerLevel", *level, channel);
      if (current)
        std::cout << phy->getName() << "[" << channel << "].powerLevel = " << *current << std::endl;
    }

    /* Each agent that provides the baseband service has a power level of its own, for the signals
       it transmits. It is an array, with one value for each output channel, and setting it to one
       number sets them all. */
    for (const AgentID &bb : sock.agentsForService(Services::BASEBAND)) {
      if (level) bb.set("powerLevel", *level);
      std::cout << bb.getName() << ".powerLevel = [";
      std::vector<float> levels =
          bb.get<std::vector<float>>("powerLevel").value_or(std::vector<float>());
      for (size_t c = 0; c < levels.size(); c++) std::cout << (c == 0 ? "" : ", ") << levels[c];
      std::cout << "]" << std::endl;
    }
  } catch (const std::exception &e) {
    fail(e.what());
  }
  return 0;
}
