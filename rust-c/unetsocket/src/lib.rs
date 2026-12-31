//! UnetSocket API to communicate over an underwater network through a node
//! running UnetStack.
//!
//! ```no_run
//! use unetsocket::{Protocol, UnetSocket};
//!
//! fn main() -> unetsocket::Result<()> {
//!     let sock = UnetSocket::new("localhost", 1101)?;
//!     sock.bind(Protocol::USER);
//!     sock.set_timeout(10_000);
//!     if let Some(addr) = sock.host("B")? {
//!         sock.send_to(b"hello!", addr, Protocol::USER)?;
//!     }
//!     if let Some(ntf) = sock.receive()? {
//!         println!("{:?} from node {}", ntf.data, ntf.from);
//!     }
//!     Ok(())
//! }
//! ```

mod constants;
pub mod messages;
mod signals;
mod socket;

pub use constants::{Address, MimeType, Protocol, Services, Topics};
pub use fjage::{
    AgentID, Complex, DoubleArray, FjageError as Error, FloatArray, FromValue, Gateway,
    GenericMessage, Message, Options, Parameters, Performative, Result, Timeout, Value,
};
pub use messages::{Priority, Robustness};
pub use socket::{SendMode, UnetSocket};
