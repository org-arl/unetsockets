/*
 * Support code for the examples: command-line arguments, and reading and
 * printing values and signals. A program does not need any of this to use
 * UnetSockets.
 */

#ifndef SUPPORT_H
#define SUPPORT_H

#include <unetsocket.h>

/* Prints the usage and ends the program if the number of arguments, after the name of the
   program, is not between `least` and `most`. */
void check_arguments(int argc, int least, int most, const char *usage);

/* Prints a message and ends the program. */
void fail(const char *message);

/* Ends the program with a message if `err`, as a library call stored it, reports a failure. */
void check(int err);

/* The number that a text holds, such as -6 or 0.5. Ends the program if the text is not a number. */
double number(const char *text);

/* The whole number that a text holds, such as a port. Ends the program if the text is not one. */
int whole_number(const char *text);

/* Reads the address that a text holds, such as 31. Returns false if the text is not a number. */
bool address_from_text(const char *text, int32_t *address);

/* Splits phy[1] into phy and 1. Without an index, the index is -1. `name` has room for 64
   characters. */
void agent_and_index(const char *text, char *name, int32_t *index);

/* Sets a parameter to the value that a text stands for: a number, true or false, or else the
   text itself. `index` is -1 for a parameter without an index. Returns true if the agent reports
   the parameter after the change. */
bool set_from_text(const AgentID *agent, const char *name, int32_t index, const char *text);

/* Prints one value of a map, whatever its type. */
void print_value(const Map *map, const char *name);

/* Reads a signal from standard input, one sample to a line. A line with two numbers is a complex
   sample, and a line with one number is a real sample. Ends the program if a line holds anything
   else, or if the lines are not all of one kind. The signal is valid until the next call. */
FloatArray read_signal(void);

/* Prints a signal, one sample to a line, in the form that read_signal() reads. */
void print_signal(FloatArray signal);

#endif
