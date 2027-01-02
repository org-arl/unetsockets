//! Prints the transmit power level of each channel of the modem and of its
//! baseband signals, or sets them all, much like the `plvl` command of the UnetStack shell.
//!
//!     plvl <host> <port> [level]
//!
//! `host` and `port` are those of a node running UnetStack, and `level` is
//! the power level to set, in dB.
//!
//!     plvl localhost 1101          print the power levels
//!     plvl localhost 1101 -6       set them all to -6 dB, and print them

use unetsocket::{Services, UnetSocket};

fn main() {
    if let Err(error) = run() {
        support::fail(&error.to_string());
    }
}

fn run() -> unetsocket::Result<()> {
    let args = support::arguments("plvl <host> <port> [level]", 2, 3);
    let (host, port) = (&args[0], support::number(&args[1]));
    let level: Option<f64> = args.get(2).map(|text| support::number(text));

    let sock = UnetSocket::new(host, port)?;
    let Some(phy) = sock.agent_for_service(Services::PHYSICAL)? else {
        support::fail("the node has no physical service");
    };

    // The power level is an indexed parameter, with one value for each
    // channel of the modem: 1 is the control channel and 2 the data channel.
    // Asking for an Option gives None past the last channel, where the
    // parameter has no value.
    for channel in 1.. {
        let current: Option<f64> = phy.get_indexed("powerLevel", channel)?;
        if current.is_none() {
            break;
        }

        // A modem may not accept the exact level asked for, so the level
        // is read again after the change.
        if let Some(level) = level {
            phy.set_indexed("powerLevel", channel, level)?;
        }
        let current: Option<f64> = phy.get_indexed("powerLevel", channel)?;
        if let Some(current) = current {
            println!("{phy}[{channel}].powerLevel = {current}");
        }
    }

    // Each agent that provides the baseband service has a power level of its
    // own, for the signals it transmits. It is an array, with one value for
    // each output channel, and setting it to one number sets them all.
    for bb in sock.agents_for_service(Services::BASEBAND)? {
        if let Some(level) = level {
            bb.set("powerLevel", level)?;
        }
        let current: Vec<f32> = bb.get("powerLevel")?;
        println!("{bb}.powerLevel = {current:?}");
    }

    sock.close();
    Ok(())
}
