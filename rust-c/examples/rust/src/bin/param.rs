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

    if args.len() == 3 {
        // All the parameters at once. The names are the ones the agent
        // reports, such as `org.arl.unet.phy.PhysicalParam.MTU`.
        for (name, value) in &agent.get_all_indexed(index)? {
            if !matches!(value, Value::Null) {
                println!("{name} = {}", support::text_from_value(value));
            }
        }
    }

    if args.len() == 4 {
        // One parameter, by its short name. Asking for a Value accepts any
        // type.
        let name = &args[3];
        let value: Value = agent.get_indexed(name, index)?;
        if matches!(value, Value::Null) {
            support::fail("the agent has no such parameter");
        }
        println!("{name} = {}", support::text_from_value(&value));
    }

    if args.len() == 5 {
        // A parameter is set to a number, true or false, or text. The result
        // is the value that the agent reports after the change.
        let name = &args[3];
        let value = support::value_from_text(&args[4]);
        let changed = agent.set_indexed(name, index, value)?;
        println!("{name} = {}", support::text_from_value(&changed));
    }

    sock.close();
    Ok(())
}
