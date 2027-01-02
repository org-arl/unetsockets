//! Prints the text messages that a node receives, until it is interrupted.
//!
//!     rx <host> <port>
//!
//! `host` and `port` are those of a node running UnetStack. Use `tx` on
//! another node to send a message.

use unetsocket::{Protocol, UnetSocket};

fn main() {
    if let Err(error) = run() {
        support::fail(&error.to_string());
    }
}

fn run() -> unetsocket::Result<()> {
    let args = support::arguments("rx <host> <port>", 2, 2);
    let (host, port) = (&args[0], support::number(&args[1]));

    let sock = UnetSocket::new(host, port)?;

    // A bound socket receives only the datagrams of one protocol. An unbound
    // socket receives those of every protocol that a socket can carry.
    sock.bind(Protocol::USER);

    // By default receive() waits until a datagram arrives. After
    // set_timeout(), it returns None when the time is up.
    while let Some(ntf) = sock.receive()? {
        let data = ntf.data.unwrap_or_default();
        let text = String::from_utf8_lossy(&data);
        println!("from node {}: {text}", ntf.from);
    }

    sock.close();
    Ok(())
}
