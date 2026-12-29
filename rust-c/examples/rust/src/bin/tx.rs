//! Sends a text message to a node.
//!
//!     tx <host> <port> <node> <text>
//!
//! `host` and `port` are those of a node running UnetStack. `node` is the
//! node to send to, given by its name, such as `B`, or its address, such as `31`.

use unetsocket::{Protocol, UnetSocket};

fn main() {
    if let Err(error) = run() {
        support::fail(&error.to_string());
    }
}

fn run() -> unetsocket::Result<()> {
    let args = support::arguments("tx <host> <port> <node> <text>", 4, 4);
    let (host, port, node, text) = (&args[0], support::number(&args[1]), &args[2], &args[3]);

    let sock = UnetSocket::new(host, port)?;

    // host() asks for the address of a node by its name.
    let address = match node.parse() {
        Ok(address) => Some(address),
        Err(_) => sock.host(node)?,
    };
    let Some(address) = address else {
        support::fail(&format!("node {node} is not known"));
    };

    // send_to() returns true once the node has accepted the datagram. After
    // set_reliability(Some(true)), it waits until the datagram is delivered.
    if sock.send_to(text.as_bytes(), address, Protocol::USER)? {
        println!("sent to node {address}");
    } else {
        println!("not sent");
    }

    sock.close();
    Ok(())
}
