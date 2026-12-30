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

#include "support.h"
#include <stdio.h>
#include <unetsocket.h>

int main(int argc, char **argv) {
  check_arguments(argc, 2, 3, "plvl <host> <port> [level]");
  const char *host = argv[1];
  int port = whole_number(argv[2]);
  bool change = argc > 3;
  double level = change ? number(argv[3]) : 0;

  UnetSocket *sock = new_UnetSocket(host, port, NULL, NULL);
  if (sock == NULL) fail("cannot connect to the node");

  /* A call that fails stores the reason in its last argument, which check() in support.c
     reports. */
  int err;
  AgentID *phy = UnetSocket_agentForService(sock, Services_PHYSICAL, &err);
  check(err);
  if (phy == NULL) fail("the node has no physical service");

  /* The power level is an indexed parameter, with one value for each channel of the modem: 1 is
     the control channel and 2 the data channel. The getter returns false past the last channel,
     where the parameter has no value. */
  double current = 0;
  for (int32_t channel = 1; AgentID_getIndexedDouble(phy, "powerLevel", channel, &current, &err);
       channel++) {

    /* A modem may not accept the exact level asked for, so the setter also gives the level that
       the modem reports after the change. */
    if (change) {
      AgentID_setIndexedDouble(phy, "powerLevel", channel, level, &current, &err);
      check(err);
    }
    printf("%s[%d].powerLevel = %g\n", AgentID_getName(phy), channel, current);
  }

  check(err);

  /* Each agent that provides the baseband service has a power level of its own, for the signals
     it transmits. It is an array, with one value for each output channel, and setting it to one
     number sets them all. */
  size_t agents = 0;
  AgentID **bb = UnetSocket_agentsForService(sock, Services_BASEBAND, &agents, &err);
  check(err);
  for (size_t i = 0; i < agents; i++) {
    if (change) {
      AgentID_setDouble(bb[i], "powerLevel", level, NULL, &err);
      check(err);
    }

    /* A getter of an array gives its length too, and the array is released after use. */
    size_t count = 0;
    float *levels = AgentID_getFloats(bb[i], "powerLevel", &count, &err);
    check(err);
    printf("%s.powerLevel = [", AgentID_getName(bb[i]));
    for (size_t c = 0; c < count; c++) printf(c == 0 ? "%g" : ", %g", levels[c]);
    printf("]\n");
    unet_free(levels);
  }
  unet_free(bb);

  unet_free(phy);
  unet_free(sock);
  return 0;
}
