# Builds the C examples against libunetsocket.
#
# Build the library first, with `make` in ../../unetsocket-c. A program of
# your own needs the same two things as these: the include folder and the
# library.

UNETSOCKET = ../../unetsocket-c/build
CC ?= cc
# GCC warns about each field given to a new_...() message, since the field is also set to its default.
CFLAGS = -std=c99 -Wall -Wextra -Wno-override-init -I$(UNETSOCKET)/include
LIBS = $(UNETSOCKET)/libunetsocket.a -lm

# Linux needs a few more system libraries than macOS.
ifneq ($(shell uname -s),Darwin)
  LIBS += -lpthread -ldl
endif

EXAMPLES = tx rx lookup param plvl txsignal rxsignal

all: $(addprefix build/,$(EXAMPLES))

# support.c holds the code that the examples share, such as reading the command line.
build/%: %.c support.c support.h $(UNETSOCKET)/libunetsocket.a
	mkdir -p build
	$(CC) $(CFLAGS) $< support.c $(LIBS) -o $@

clean:
	rm -rf build

.PHONY: all clean
