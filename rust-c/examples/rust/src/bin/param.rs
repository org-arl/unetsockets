//! Reads all the parameters of an agent, reads one, or changes one.
//!
//!     param <host> <port> <agent> [name [value]]
//!
//! `host` and `port` are those of a node running UnetStack. `agent` is the
//! name of an agent, such as `phy`. For an indexed parameter, the index goes
//! with the agent, as in `phy[1]`.
//!
//!     param localhost 1101 phy                        all the parameters of phy
//!     param localhost 1101 phy MTU                    one parameter
//!     param localhost 1101 phy[1] powerLevel -10      change a parameter

use unetsocket::{UnetSocket, Value};

fn main() {
    if let Err(error) = run() {
        support::fail(&error.to_string());
    }
}

fn run() -> unetsocket::Result<()> {
    let args = support::arguments("param <host> <port> <agent> [name [value]]", 3, 5);
    let (host, port) = (&args[0], support::number(&args[1]));
    let (agent, index) = support::agent_and_index(&args[2]);

    let sock = UnetSocket::new(host, port)?;
    let agent = sock.agent(agent);

    if args.len() == 5 {
        // A parameter is set to a number, true or false, or text.
        let value = support::value_from_text(&args[4]);
        agent.set_indexed(&args[3], index, value)?;
    }

    // All the parameters at once come as a map. Its keys are the names the
    // agent reports, such as `org.arl.unet.DatagramParam.MTU`, and get() also
    // accepts the short name.
    let all = agent.get_all_indexed(index)?;
    if args.len() == 3 {
        for (name, value) in &all {
            if !matches!(value, Value::Null) {
                println!("{name} = {}", support::text_from_value(value));
            }
        }
    } else {
        let name = &args[3];
        match all.get(name) {
            Some(value) if !matches!(value, Value::Null) => {
                println!("{name} = {}", support::text_from_value(value));
            }
            _ => support::fail("the agent has no such parameter"),
        }
    }

    sock.close();
    Ok(())
}
