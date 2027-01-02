# UnetSockets for Rust, C and C++

A library to communicate over an underwater network through a node running [UnetStack](https://unetstack.net/), from programs written in Rust, C or C++.

The library gives each language the same UnetSocket API that Java, Python, Julia and JavaScript have: open a socket through a node, send and receive datagrams, look up nodes and agents, and reach the parameters and messages of the agents of the node. It is built on the [fjåge gateway for Rust and C](https://github.com/org-arl/fjage/tree/master/gateways), and contains it, so a program needs only this one library.

## Contents

- `unetsocket` is the Rust crate.
- `unetsocket-c` builds `libunetsocket` with the headers `unetsocket.h` for C and `unetsocket.hpp` for C++.
- `examples` holds small command-line tools in each of the three languages.
- `test` holds the scripts that run the tests against a simulated network.
- `doc` describes the interface of each language: [Rust](doc/rust.md), [C](doc/c.md) and [C++](doc/cpp.md).

## Requirements

- Rust 1.85 or later, with Cargo. Building the C and C++ library needs it too.
- For C, a C99 compiler. For C++, a C++17 compiler.
- `make`, for the C and C++ library, tests and examples. On Windows, CMake 3.21 or later takes its place.

The library is tested on macOS with Clang, on Linux with GCC and on Windows with Microsoft's compiler.

## Rust

Add the crate to `Cargo.toml`:

```toml
[dependencies]
unetsocket = { git = "https://github.com/org-arl/unetsockets" }
```

A first program sends a datagram to node B and waits for one in return:

```rust
use unetsocket::{Protocol, UnetSocket};

fn main() -> unetsocket::Result<()> {
    let sock = UnetSocket::new("localhost", 1101)?;
    sock.bind(Protocol::USER);
    sock.set_timeout(10_000);
    if let Some(address) = sock.host("B")? {
        sock.send_to(b"hello!", address, Protocol::USER)?;
    }
    if let Some(ntf) = sock.receive()? {
        println!("{:?} from node {}", ntf.data, ntf.from);
    }
    Ok(())
}
```

## C and C++

Build the library:

```sh
cd unetsocket-c
make
```

This gives `build/libunetsocket.a`, the shared library `build/libunetsocket.dylib` or `build/libunetsocket.so`, and the headers in `build/include`. A program is compiled with the include folder and linked with the library:

```sh
cc -std=c99 -Ibuild/include hello.c build/libunetsocket.a -lm -o hello
c++ -std=c++17 -Ibuild/include hello.cpp build/libunetsocket.a -lm -o hello
```

On Linux, add `-lpthread -ldl`.

The same first program in C:

```c
#include <unetsocket.h>
#include <stdio.h>

int main(void) {
  UnetSocket *sock = new_UnetSocket("localhost", 1101, NULL, NULL);
  if (sock == NULL) return 1;
  UnetSocket_bind(sock, Protocol_USER);
  UnetSocket_setTimeout(sock, 10000);
  int32_t address = UnetSocket_host(sock, "B", NULL);
  if (address >= 0)
    UnetSocket_sendTo(sock, (const uint8_t *)"hello!", 6, address, Protocol_USER, NULL);
  DatagramNtf *ntf = UnetSocket_receive(sock, NULL);
  if (ntf != NULL) printf("%zu bytes from node %d\n", ntf->data.length, ntf->from);
  unet_free(ntf);
  unet_free(sock);
  return 0;
}
```

And in C++:

```cpp
#include <unetsocket.hpp>
#include <iostream>

using namespace unetsocket;

int main() {
  try {
    UnetSocket sock("localhost", 1101);
    sock.bind(Protocol::USER);
    sock.setTimeout(10000);
    if (auto address = sock.host("B")) sock.send("hello!", *address, Protocol::USER);
    if (auto ntf = sock.receive())
      std::cout << ntf->data->size() << " bytes from node " << ntf->from << std::endl;
  } catch (const Error &e) {
    std::cerr << e.what() << std::endl;
    return 1;
  }
  return 0;
}
```

### Windows

On Windows there is no `make`. The library is built with `cargo`, in this folder:

```sh
cargo build --release -p unetsocket-c
```

This gives `target/release/unetsocket_c.lib`, and `unetsocket_c.dll` next to it. The headers are in `unetsocket-c/include`, and those of the fjåge gateway in the `fjage-c/include` folder of its sources, which `cargo metadata` locates.

A program built with Microsoft's compiler links `unetsocket_c.lib` and the Windows libraries `kernel32`, `advapi32`, `ntdll`, `userenv`, `ws2_32`, `dbghelp`, `bcrypt` and `synchronization`. The compiler option `/Zc:preprocessor` is required: without it, the macros in the headers do not compile. To use the DLL instead, link `unetsocket_c.dll.lib` and keep `unetsocket_c.dll` next to the program.

`unetsocket-c/CMakeLists.txt` does all of this, and builds the tests and the examples too. A program of your own can use it with `add_subdirectory()` and link the target `unetsocket`; a C++ program must also ask CMake for C++17. To build:

```sh
cmake -S unetsocket-c -B unetsocket-c/build/cmake
cmake --build unetsocket-c/build/cmake --config Release
```

In our tests on Windows, opening a socket to `localhost` takes about two seconds longer than on other systems. The likely cause is that Windows tries IPv6 first and UnetStack listens on IPv4 only, in which case giving the node as `127.0.0.1` avoids the wait.

## Examples

The examples are small command-line tools. Each is useful as it is, and short enough to read as a starting point for a program of your own. The same seven tools exist in Rust, C and C++, and the code that they share, such as reading the command line, is kept apart in a support file.

| Tool | Purpose |
| --- | --- |
| `tx <host> <port> <node> <text>` | Send a text message to a node, by name or address |
| `rx <host> <port>` | Print the text messages that a node receives |
| `lookup <host> <port> [node]...` | Print the name and address of the node, the addresses of other nodes by name, and the agents that provide some services |
| `param <host> <port> <agent> [name [value]]` | Read all the parameters of an agent, read one, or change one |
| `plvl <host> <port> [level]` | Print the transmit power level of each channel of the modem and of its baseband signals, or set them all |
| `rxsignal <host> <port> [samples]` | Record a baseband signal and print its samples |
| `txsignal <host> <port> < samples.txt` | Transmit a signal read from standard input |

Here `host` and `port` are those of a node running UnetStack, such as `localhost` and `1101` for the first node of a simulation.

To build and run a Rust example:

```sh
cargo run -p unetsocket-examples --bin lookup -- localhost 1101 B
```

To build the C or C++ examples, build the library first, and then:

```sh
cd examples/c        # or examples/cpp
make
build/lookup localhost 1101 B
```

## Tests

The tests run against a two-node simulation of UnetStack, which they start from a local copy of UnetStack. The community edition is enough.

```sh
UNET_HOME=/path/to/unet test/run.sh
```

The script starts the simulation, runs the Rust, C and C++ tests, and stops the simulation. It needs TCP ports 1101 and 1102 to be free. The tests of the message classes need no simulation, and run with `cargo test -p unetsocket --test messages`.

On Windows, start the simulation by hand in one command prompt, from the `test` folder. `UNET_HOME` is the folder of UnetStack, and must end with a backslash:

```bat
set UNET_HOME=C:\path\to\unet\
%UNET_HOME%bin\unet.bat 2-node-network.groovy
```

Then run the tests in another, from this folder, after the CMake build above:

```bat
set UNET_TEST_PORT=1101
cargo test -p unetsocket
ctest --test-dir unetsocket-c/build/cmake -C Release
```

The workflow `rust-c.yml`, in the `.github/workflows` folder of the repository, runs the tests on Ubuntu and on Windows, against the community edition of UnetStack.

## Message classes

The files `unetsocket/src/messages.rs`, `unetsocket-c/include/unetsocket/messages.h` and `unetsocket-c/include/unetsocket/messages.hpp` hold the message classes of UnetStack. They are generated from the Java classes of UnetStack and are not to be edited by hand.

Two things differ from the Java classes.

A field that is never null by default in Java, such as `priority`, cannot be unset here. If a node sends null for it, the message is read with the default of the field.

Four fields can hold values of any type: `paramValues` of `ParamChangeNtf`, `details` of `SystemNtf`, `exception` of `AbnormalTerminationNtf` and `tasks` of `ScheduledTaskRsp`. How a program reads them depends on the language:

- In Rust, each is a field of the message, as a `Value`, a list of them or a map of them.
- In C, none is in the struct. `paramValues`, `details` and `exception` are read by name from the message.
- In C++, `paramValues` is a member of type `fjage::Map`. `details` and `exception` are not members, and are read by name from the message.

To read a field by name, receive the message without naming a class. The gateway then gives a message of any class, which holds its fields by name. The program checks its class, and reads the field with the type it expects:

```c
Message *msg;
while ((msg = Gateway_receive(gw, 1000, &err)) != NULL) {
  SystemNtf *ntf = Message_as(SystemNtf, msg);        /* NULL if it is not a SystemNtf */
  if (ntf != NULL) {
    const char *text = Message_getString(msg, "details");
    if (text != NULL) printf("%s: %s\n", ntf->level, text);
  }
  unet_free(msg);
}
```

```cpp
while (auto msg = gw.receive(1000)) {
  if (auto ntf = msg->as<SystemNtf>()) {              // empty if it is not a SystemNtf
    if (auto text = msg->get<std::string>("details")) std::cout << ntf->level << ": " << *text << std::endl;
    else if (auto map = msg->get<fjage::Map>("details")) std::cout << map->size() << " values" << std::endl;
  }
}
```

`details` can be a text, a number or a map, so the program asks for each type that it can handle. In C++, a message received as its own class, with `gw.receive<SystemNtf>()`, gives no access to these fields.

A list of objects cannot be read in C or C++ yet. This affects `tasks`, which is a list of scheduled tasks, and the stack trace inside `exception`. Only a Rust program can read them.

## License

MIT, as the rest of this repository.
