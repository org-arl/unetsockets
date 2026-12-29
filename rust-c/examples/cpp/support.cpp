#include "support.hpp"

#include <complex>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <vector>

using namespace unetsocket;

void checkArguments(int argc, int least, int most, const std::string &usage) {
  int count = argc - 1;
  if (count < least || count > most) {
    std::cerr << "usage: " << usage << std::endl;
    std::exit(2);
  }
}

void fail(const std::string &message) {
  std::cerr << message << std::endl;
  std::exit(1);
}

/* The number that a text holds, or nothing if the text is not all a number. */
static std::optional<double> numberFromText(const std::string &text) {
  char *end = nullptr;
  double number = std::strtod(text.c_str(), &end);
  if (text.empty() || *end != '\0') return std::nullopt;
  return number;
}

/* The whole number that a text holds, or nothing if the text is not all a whole number. */
static std::optional<int> wholeNumberFromText(const std::string &text) {
  char *end = nullptr;
  long number = std::strtol(text.c_str(), &end, 10);
  if (text.empty() || *end != '\0') return std::nullopt;
  return static_cast<int>(number);
}

double number(const std::string &text) {
  std::optional<double> value = numberFromText(text);
  if (!value) fail(text + " is not a number");
  return *value;
}

int wholeNumber(const std::string &text) {
  std::optional<int> value = wholeNumberFromText(text);
  if (!value) fail(text + " is not a whole number");
  return *value;
}

std::optional<int32_t> addressFromText(const std::string &text) {
  return wholeNumberFromText(text);
}

std::pair<std::string, int32_t> agentAndIndex(const std::string &text) {
  size_t open = text.find('[');
  if (open == std::string::npos) return {text, NO_INDEX};
  size_t close = text.find(']', open);
  return {text.substr(0, open), wholeNumber(text.substr(open + 1, close - open - 1))};
}

bool setFromText(const AgentID &agent, const std::string &name, int32_t index,
                 const std::string &text) {
  if (std::optional<double> value = numberFromText(text))
    return agent.set(name, *value, index).has_value();
  if (text == "true" || text == "false") return agent.set(name, text == "true", index).has_value();
  return agent.set(name, text, index).has_value();
}

void printValue(const Map &map, const std::string &name) {
  std::cout << name << " = ";
  if (!map.contains(name)) std::cout << "no value";
  else if (auto flag = map.get<bool>(name)) std::cout << (*flag ? "true" : "false");
  else if (auto whole = map.get<int64_t>(name)) std::cout << *whole;
  else if (auto number = map.get<double>(name)) std::cout << *number;
  else if (auto text = map.get<std::string>(name)) std::cout << *text;
  else std::cout << "an array or a map";
  std::cout << std::endl;
}

FloatArray readSignal() {
  std::vector<float> real;
  std::vector<std::complex<float>> complex;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream numbers(line);
    float re = 0, im = 0;
    if (!(numbers >> re)) continue;
    if (numbers >> im) complex.emplace_back(re, im);
    else real.push_back(re);
  }
  if (!complex.empty()) return FloatArray(complex);
  return FloatArray(real);
}

void printSignal(const FloatArray &signal) {
  std::cout.precision(9);
  if (signal.isComplex()) {
    for (const std::complex<float> &sample : signal.complex())
      std::cout << sample.real() << " " << sample.imag() << "\n";
  } else {
    for (float sample : signal.real()) std::cout << sample << "\n";
  }
}
