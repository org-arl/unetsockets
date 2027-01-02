/*
 * Support code for the examples: command-line arguments, and reading and
 * printing values and signals. A program does not need any of this to use
 * UnetSockets.
 */

#ifndef SUPPORT_HPP
#define SUPPORT_HPP

#include <optional>
#include <string>
#include <unetsocket.hpp>
#include <utility>

/* Prints the usage and ends the program if the number of arguments, after the name of the
   program, is not between `least` and `most`. */
void checkArguments(int argc, int least, int most, const std::string &usage);

/* Prints a message and ends the program. */
[[noreturn]] void fail(const std::string &message);

/* The number that a text holds, such as -6 or 0.5. Ends the program if the text is not a number. */
double number(const std::string &text);

/* The whole number that a text holds, such as a port. Ends the program if the text is not one. */
int wholeNumber(const std::string &text);

/* The address that a text holds, such as 31, or nothing if the text is not a number. */
std::optional<int32_t> addressFromText(const std::string &text);

/* Splits phy[1] into phy and 1. Without an index, the index is unetsocket::NO_INDEX. */
std::pair<std::string, int32_t> agentAndIndex(const std::string &text);

/* Sets a parameter to the value that a text stands for: a number, true or false, or else the
   text itself. Returns true if the agent reports the parameter after the change. */
bool setFromText(const unetsocket::AgentID &agent, const std::string &name, int32_t index,
                 const std::string &text);

/* Prints one value of a map, whatever its type. */
void printValue(const unetsocket::Map &map, const std::string &name);

/* Reads a signal from standard input, one sample to a line. A line with two numbers is a complex
   sample, and a line with one number is a real sample. Ends the program if a line holds anything
   else, or if the lines are not all of one kind. */
unetsocket::FloatArray readSignal();

/* Prints a signal, one sample to a line, in the form that readSignal() reads. */
void printSignal(const unetsocket::FloatArray &signal);

#endif
