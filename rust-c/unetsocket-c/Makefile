# Builds libunetsocket from the Rust sources, and the C and C++ tests.
#
#   make        library and headers, in build/
#   make test   tests against a two-node UnetStack simulation, with node A on port UNET_TEST_PORT
#   make test-shared   the C tests again, linked against the shared library

CARGO ?= cargo
CC ?= cc
CXX ?= c++
BUILD = build
TARGET = ../target/release
# GCC warns about each field given to a new_...() message, since the field is also set to its default.
CFLAGS = -std=c99 -pedantic -Wall -Wextra -Wno-override-init -Werror -g -I$(BUILD)/include
CXXFLAGS = -std=c++17 -pedantic -Wall -Wextra -Werror -g -I$(BUILD)/include
SANITIZE ?= -fsanitize=address,undefined -fno-omit-frame-pointer

UNAME := $(shell uname -s)
ifeq ($(UNAME),Darwin)
  SHARED = libunetsocket.dylib
  SHARED_BUILT = libunetsocket_c.dylib
  SYSLIBS = -lm
else
  SHARED = libunetsocket.so
  SHARED_BUILT = libunetsocket_c.so
  SYSLIBS = -lgcc_s -lutil -lrt -lpthread -lm -ldl -lc
endif

# the headers of the fjåge C gateway come from the sources that Cargo built the library with
FJAGE_INCLUDE = $(shell $(CARGO) metadata --format-version 1 | tr ',' '\n' | sed -n 's|^"manifest_path":"\(.*\)/fjage-c/Cargo.toml"$$|\1/fjage-c/include|p')

.PHONY: all lib test test-names test-c test-cpp test-shared clean

all: lib

lib: FORCE
	$(CARGO) build --release -p unetsocket-c
	mkdir -p $(BUILD)/include
	cp $(TARGET)/libunetsocket_c.a $(BUILD)/libunetsocket.a
	cp $(TARGET)/$(SHARED_BUILT) $(BUILD)/$(SHARED)
ifeq ($(UNAME),Darwin)
	install_name_tool -id @rpath/$(SHARED) $(BUILD)/$(SHARED)
endif
	test -f "$(FJAGE_INCLUDE)/fjage.h" || { echo "headers of the fjage C gateway not found"; exit 1; }
	cp -R "$(FJAGE_INCLUDE)"/. include/. $(BUILD)/include/

FORCE:

$(BUILD)/test_c: tests/test.c lib
	$(CC) $(CFLAGS) $(SANITIZE) $< $(BUILD)/libunetsocket.a $(SYSLIBS) -lpthread -o $@

$(BUILD)/test_cpp: tests/test.cpp lib
	$(CXX) $(CXXFLAGS) $(SANITIZE) $< $(BUILD)/libunetsocket.a $(SYSLIBS) -lpthread -o $@

$(BUILD)/test_names: tests/names.c lib
	$(CC) $(CFLAGS) $< $(BUILD)/libunetsocket.a $(SYSLIBS) -lpthread -o $@

# links against the shared library instead of the static one
$(BUILD)/test_shared: tests/test.c lib
	$(CC) $(CFLAGS) $< -L$(BUILD) -lunetsocket -Wl,-rpath,$(abspath $(BUILD)) -lpthread -lm -o $@

test: test-names test-c test-cpp

test-names: $(BUILD)/test_names
	$(BUILD)/test_names

test-shared: $(BUILD)/test_shared
	$(BUILD)/test_shared

test-c: $(BUILD)/test_c
	$(BUILD)/test_c

test-cpp: $(BUILD)/test_cpp
	$(BUILD)/test_cpp

clean:
	rm -rf $(BUILD)
