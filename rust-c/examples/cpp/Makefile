# Builds the C++ examples against libunetsocket.
#
# Build the library first, with `make` in ../../unetsocket-c. A program of
# your own needs the same two things as these: the include folder and the
# library.

UNETSOCKET = ../../unetsocket-c/build
CXX ?= c++
CXXFLAGS = -std=c++17 -Wall -Wextra -I$(UNETSOCKET)/include
LIBS = $(UNETSOCKET)/libunetsocket.a -lm

# Linux needs a few more system libraries than macOS.
ifneq ($(shell uname -s),Darwin)
  LIBS += -lpthread -ldl
endif

EXAMPLES = tx rx lookup param plvl txsignal rxsignal

all: $(addprefix build/,$(EXAMPLES))

# support.cpp holds the code that the examples share, such as reading the command line.
build/%: %.cpp support.cpp support.hpp $(UNETSOCKET)/libunetsocket.a
	mkdir -p build
	$(CXX) $(CXXFLAGS) $< support.cpp $(LIBS) -o $@

clean:
	rm -rf build

.PHONY: all clean
