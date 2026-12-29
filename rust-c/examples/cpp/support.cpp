#include "support.hpp"

#include <complex>
#include <cstdlib>
#include <iostream>
#include <limits>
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
  if (number < std::numeric_limits<int>::min() || number > std::numeric_limits<int>::max())
    return std::nullopt;
  return static_cast<int>(number);
}

double number(const std::string &text) {
  std::optional<double> value = numberFromText(text);
  if (!value) fail(text + " is not a number");
  return *value;
}

int wholeNumber(const std::string &text) {
  std::optional<int> value = wholeNumberFromText(text);
  if (!value) fail(text + " is not a number");
  return *value;
}

std::optional<int32_t> addressFromText(const std::string &text) {
  return wholeNumberFromText(text);
}

std::pair<std::string, int32_t> agentAndIndex(const std::string &text) {
  size_t open = text.find('[');
  if (open == std::string::npos) return {text, NO_INDEX};
  std::string index = text.substr(open + 1);
  if (!index.empty() && index.back() == ']') index.pop_back();
  return {text.substr(0, open), wholeNumber(index)};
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
    std::istringstream words(line);
    std::vector<float> numbers;
    std::string word;
    while (words >> word) numbers.push_back(static_cast<float>(number(word)));
    if (numbers.empty()) continue;
    if (numbers.size() > 2) fail("each line of a signal holds one or two numbers");
    if (numbers.size() == 2) complex.emplace_back(numbers[0], numbers[1]);
    else real.push_back(numbers[0]);
    if (!real.empty() && !complex.empty())
      fail("the samples of a signal are all real or all complex");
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
