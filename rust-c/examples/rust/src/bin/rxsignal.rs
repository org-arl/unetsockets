//! Records a signal at a node and prints it, one sample to a line.
//!
//!     rxsignal <host> <port> [samples]
//!
//! `host` and `port` are those of a node running UnetStack, and `samples` is
//! the number of samples to record. The signal is a baseband signal, so each
//! sample is a complex number, printed as its real and imaginary part.
//! `txsignal` reads the same form.

use unetsocket::messages::{RecordBasebandSignalReq, RxBasebandSignalNtf};
use unetsocket::{GenericMessage, Performative, Services, UnetSocket};

fn main() {
    if let Err(error) = run() {
        support::fail(&error.to_string());
    }
}

fn run() -> unetsocket::Result<()> {
    let args = support::arguments("rxsignal <host> <port> [samples]", 2, 3);
    let (host, port) = (&args[0], support::number(&args[1]));
    let samples = if args.len() > 2 { support::number(&args[2]) } else { 1024 };
    if samples < 1 {
        support::fail("the number of samples must be at least 1");
    }

    let sock = UnetSocket::new(host, port)?;

    // Signals are handled by the agent that provides the baseband service.
    let Some(bb) = sock.agent_for_service(Services::BASEBAND)? else {
        support::fail("the node has no baseband service");
    };

    // The agent first answers the request, and sends the signal later.
    let req = RecordBasebandSignalReq {
        rec_length: Some(samples),
        ..Default::default()
    };
    let rsp: Option<GenericMessage> = bb.request(&req, 5000u64)?;
    let agreed = rsp.is_some_and(|rsp| rsp.perf == Some(Performative::Agree));
    if !agreed {
        support::fail("the node did not accept the request");
    }

    // The signal arrives as a message in reply to the request. The socket's
    // gateway gives access to messages other than datagrams.
    let gw = sock.gateway();
    let ntf: Option<RxBasebandSignalNtf> = gw.receive_reply(&req.message_id, 10_000u64)?;
    let Some(ntf) = ntf else {
        support::fail("no signal arrived");
    };
    eprintln!("carrier frequency {} Hz, sampling rate {} Hz", ntf.fc, ntf.fs);

    // The signal is a FloatArray, which is complex for a baseband signal and
    // real for a passband signal.
    let Some(signal) = &ntf.signal else {
        support::fail("no signal arrived");
    };
    support::print_signal(signal);

    sock.close();
    Ok(())
}
