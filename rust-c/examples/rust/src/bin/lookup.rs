//! Prints the name and address of a node, the addresses of other nodes by
//! name, and the agents that provide some of the services.
//!
//!     lookup <host> <port> [node]...
//!
//! `host` and `port` are those of a node running UnetStack. Each `node` is
//! the name of a node to look up, such as `B`.

use unetsocket::{Services, UnetSocket};

fn main() {
    if let Err(error) = run() {
        support::fail(&error.to_string());
    }
}

fn run() -> unetsocket::Result<()> {
    let args = support::arguments("lookup <host> <port> [node]...", 2, usize::MAX);
    let (host, port, nodes) = (&args[0], support::number(&args[1]), &args[2..]);

    let sock = UnetSocket::new(host, port)?;

    // The address of the node that the socket is connected to.
    match sock.local_address()? {
        Some(address) => println!("this node has address {address}"),
        None => println!("this node has no address"),
    }

    // The name of the node is a parameter of the agent that provides the
    // node information service. The type asked for is the type of the
    // parameter, which here is text.
    if let Some(node) = sock.agent_for_service(Services::NODE_INFO)? {
        let name: String = node.get("nodeName")?;
        println!("this node has the name {name}");
    }

    // The address of another node, by its name.
    for node in nodes {
        match sock.host(node)? {
            Some(address) => println!("node {node} has address {address}"),
            None => println!("node {node} is not known"),
        }
    }

    // One agent that provides a service, if there is any.
    match sock.agent_for_service(Services::PHYSICAL)? {
        Some(agent) => println!("the physical service is provided by {agent}"),
        None => println!("no agent provides the physical service"),
    }

    // All the agents that provide a service.
    for agent in sock.agents_for_service(Services::DATAGRAM)? {
        println!("the datagram service is provided by {agent}");
    }

    // An agent by its name. This does not check that the agent exists.
    let phy = sock.agent("phy");
    println!("the agent {phy} has the name {}", phy.name());

    sock.close();
    Ok(())
}
