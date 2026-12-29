use crate::messages::TxBasebandSignalReq;
use fjage::{FjageError, FloatArray, Result};

impl TxBasebandSignalReq {
    /// A request to transmit a signal, with its carrier frequency in Hz.
    ///
    /// A complex signal is a baseband signal, and needs a carrier frequency
    /// that is not 0. A real signal is a passband signal, and its carrier
    /// frequency must be 0. Fails with [`FjageError::InvalidArgument`] if the
    /// two do not agree.
    pub fn with_signal(signal: FloatArray, fc: f32) -> Result<TxBasebandSignalReq> {
        match &signal {
            FloatArray::Complex(_) if fc == 0.0 => Err(FjageError::InvalidArgument(
                "fc must not be 0 for a complex (baseband) signal".into(),
            )),
            FloatArray::Real(_) if fc != 0.0 => Err(FjageError::InvalidArgument(
                "fc must be 0 for a real (passband) signal".into(),
            )),
            _ => Ok(TxBasebandSignalReq {
                signal: Some(signal),
                fc,
                ..Default::default()
            }),
        }
    }
}
