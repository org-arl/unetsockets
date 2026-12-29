//! Tests of the message classes. They need no UnetStack.

use unetsocket::messages::*;
use unetsocket::*;

#[test]
fn a_message_keeps_its_fields() {
    let req = DatagramReq {
        data: Some(vec![1, 2, 3]),
        to: 31,
        protocol: Protocol::USER,
        reliability: Some(true),
        ttl: 30.0,
        priority: Priority::High,
        robustness: Robustness::Robust,
        route: Some("r1".into()),
        ..Default::default()
    };
    let wire = req.encode();
    assert_eq!(wire.class_name(), "org.arl.unet.DatagramReq");
    assert_eq!(wire.perf, Some(Performative::Request));
    let decoded = DatagramReq::decode(&wire).unwrap();
    assert_eq!(format!("{decoded:?}"), format!("{req:?}"));
}

#[test]
fn a_message_starts_with_the_defaults_of_its_class() {
    let req = DatagramReq::default();
    assert_eq!(req.priority, Priority::Normal);
    assert_eq!(req.robustness, Robustness::Normal);
    assert!(req.ttl.is_nan());
    assert_eq!(req.reliability, None);
    assert_eq!(req.data, None);
    assert_eq!(RemoteTextReq::default().mime_type, MimeType::CHAT);
    assert_eq!(RemoteMessageReq::default().mime_type, MimeType::BIN);
    assert_eq!(EditRouteReq::default().op, None);
}

#[test]
fn a_child_is_received_as_its_parent() {
    register_messages();
    let ntf = RxFrameNtf { from: 5, data: Some(vec![9]), ..Default::default() };
    let wire = ntf.encode();
    assert!(DatagramNtf::accepts(wire.class_name()));
    let parent = DatagramNtf::decode(&wire).unwrap();
    assert_eq!(parent.from, 5);
    assert_eq!(parent.data, Some(vec![9]));
    assert!(!RxFrameNtf::accepts(DatagramNtf::CLASS));
}

#[test]
fn an_enum_goes_by_its_java_name() {
    let req = EditRouteReq { op: Some(RouteInfoOperation::Change), ..Default::default() };
    let wire = req.encode();
    assert_eq!(wire.get("op"), Some(&Value::String("CHANGE".into())));
    assert_eq!(EditRouteReq::decode(&wire).unwrap().op, Some(RouteInfoOperation::Change));
    assert_eq!(Priority::VALUES.len(), 5);
    assert_eq!(Robustness::VALUES, [Robustness::Robust, Robustness::Normal]);
}

#[test]
fn a_signal_must_agree_with_its_carrier_frequency() {
    let complex = FloatArray::Complex(vec![Complex::new(1.0, 0.0)]);
    let real = FloatArray::Real(vec![1.0]);
    assert!(matches!(TxBasebandSignalReq::with_signal(complex.clone(), 0.0), Err(Error::InvalidArgument(_))));
    assert!(matches!(TxBasebandSignalReq::with_signal(real.clone(), 12000.0), Err(Error::InvalidArgument(_))));
    let req = TxBasebandSignalReq::with_signal(complex.clone(), 12000.0).unwrap();
    assert_eq!(req.fc, 12000.0);
    let decoded = TxBasebandSignalReq::decode(&req.encode()).unwrap();
    assert_eq!(decoded.signal, Some(complex));
    let req = TxBasebandSignalReq::with_signal(real.clone(), 0.0).unwrap();
    let decoded = TxBasebandSignalReq::decode(&req.encode()).unwrap();
    assert_eq!(decoded.signal, Some(real));
    assert_eq!(decoded.fc, 0.0);
}
