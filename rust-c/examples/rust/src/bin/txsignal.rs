//! Transmits a signal read from standard input, one sample to a line.
//!
//!     txsignal <host> <port> < samples.txt
//!
//! `host` and `port` are those of a node running UnetStack. A line with two
//! numbers is a complex sample, as its real and imaginary part. Such a
//! signal is a baseband signal, and is transmitted at the carrier frequency
//! of the modem. A line with one number is a real sample of a passband
//! signal. `rxsignal` prints a signal in this form.

use unetsocket::messages::TxBasebandSignalReq;
use unetsocket::{FloatArray, GenericMessage, Performative, Services, UnetSocket};

fn main() {
    if let Err(error) = run() {
        support::fail(&error.to_string());
    }
}

fn run() -> unetsocket::Result<()> {
    let args = support::arguments("txsignal <host> <port> < samples.txt", 2, 2);
    let (host, port) = (&args[0], support::number(&args[1]));

    // The signal is a FloatArray, which is complex or real.
    let signal = support::read_signal();

    let sock = UnetSocket::new(host, port)?;

    // Signals are handled by the agent that provides the baseband service.
    let Some(bb) = sock.agent_for_service(Services::BASEBAND)? else {
        support::fail("the node has no baseband service");
    };

    // A complex signal needs a carrier frequency, and a real one must have
    // 0. with_signal() fails if the signal and the frequency do not agree.
    let fc: f32 = match signal {
        FloatArray::Complex(_) => bb.get("carrierFrequency")?,
        FloatArray::Real(_) => 0.0,
    };
    let req = TxBasebandSignalReq::with_signal(signal, fc)?;

    // The agent agrees if it can transmit the signal.
    let rsp: Option<GenericMessage> = bb.request(&req, 5000u64)?;
    let agreed = rsp.is_some_and(|rsp| rsp.perf == Some(Performative::Agree));
    println!("{}", if agreed { "transmitted" } else { "not transmitted" });

    sock.close();
    Ok(())
}
