// This is an automatically generated file. Do not edit.

#[fjage::enumeration]
pub enum LinkActivity {
    #[name("TX")]
    Tx,
    #[name("RX")]
    Rx,
}

impl LinkActivity {
    pub const VALUES: [Self; 2] = [
        Self::Tx,
        Self::Rx,
    ];
}

#[fjage::enumeration]
pub enum Priority {
    #[name("URGENT")]
    Urgent,
    #[name("HIGH")]
    High,
    #[name("NORMAL")]
    Normal,
    #[name("LOW")]
    Low,
    #[name("IDLE")]
    Idle,
}

impl Priority {
    pub const VALUES: [Self; 5] = [
        Self::Urgent,
        Self::High,
        Self::Normal,
        Self::Low,
        Self::Idle,
    ];
}

#[fjage::enumeration]
pub enum ReservationStatus {
    #[name("START")]
    Start,
    #[name("END")]
    End,
    #[name("FAILURE")]
    Failure,
    #[name("CANCEL")]
    Cancel,
    #[name("REQUEST")]
    Request,
}

impl ReservationStatus {
    pub const VALUES: [Self; 5] = [
        Self::Start,
        Self::End,
        Self::Failure,
        Self::Cancel,
        Self::Request,
    ];
}

#[fjage::enumeration]
pub enum Robustness {
    #[name("ROBUST")]
    Robust,
    #[name("NORMAL")]
    Normal,
}

impl Robustness {
    pub const VALUES: [Self; 2] = [
        Self::Robust,
        Self::Normal,
    ];
}

#[fjage::enumeration]
pub enum RouteInfoOperation {
    #[name("CREATE")]
    Create,
    #[name("CHANGE")]
    Change,
    #[name("DELETE")]
    Delete,
}

impl RouteInfoOperation {
    pub const VALUES: [Self; 3] = [
        Self::Create,
        Self::Change,
        Self::Delete,
    ];
}

#[fjage::message("org.arl.unet.AgentLifecycleNtf", perf = Inform)]
pub struct AgentLifecycleNtf {
    pub agent_class_name: Option<String>,
    pub container_name: Option<String>,
}

#[fjage::message("org.arl.unet.AbnormalTerminationNtf", perf = Inform, parent = AgentLifecycleNtf)]
pub struct AbnormalTerminationNtf {
    pub agent_class_name: Option<String>,
    pub container_name: Option<String>,
    pub exception: fjage::Value,
}

#[fjage::message("org.arl.unet.AgentStartNtf", perf = Inform, parent = AgentLifecycleNtf)]
pub struct AgentStartNtf {
    pub agent_class_name: Option<String>,
    pub container_name: Option<String>,
    pub services: Option<Vec<String>>,
}

#[fjage::message("org.arl.unet.AgentTerminationNtf", perf = Inform, parent = AgentLifecycleNtf)]
pub struct AgentTerminationNtf {
    pub agent_class_name: Option<String>,
    pub container_name: Option<String>,
}

#[fjage::message("org.arl.unet.CancelReq", perf = Request)]
pub struct CancelReq {
    pub id: Option<String>,
}

#[fjage::message("org.arl.unet.CapabilityListRsp", perf = Inform)]
pub struct CapabilityListRsp {
    pub cap_set: Vec<String>,
}

#[fjage::message("org.arl.unet.CapabilityReq", perf = QueryIf)]
pub struct CapabilityReq {
    pub cap: Option<String>,
}

#[fjage::message("org.arl.unet.ClearReq", perf = Request)]
pub struct ClearReq {
}

#[fjage::message("org.arl.unet.DatagramDeliveryNtf", perf = Inform)]
pub struct DatagramDeliveryNtf {
}

#[fjage::message("org.arl.unet.remote.RemoteSuccessNtf", perf = Inform, parent = DatagramDeliveryNtf)]
pub struct RemoteSuccessNtf {
}

#[fjage::message("org.arl.unet.DatagramFailureNtf", perf = Inform)]
pub struct DatagramFailureNtf {
}

#[fjage::message("org.arl.unet.remote.RemoteFailureNtf", perf = Inform, parent = DatagramFailureNtf)]
pub struct RemoteFailureNtf {
    pub reason: Option<String>,
}

#[fjage::message("org.arl.unet.DatagramNtf", perf = Inform)]
pub struct DatagramNtf {
    pub data: Option<Vec<u8>>,
    pub from: i32,
    pub to: i32,
    pub protocol: i32,
    #[default(f32::NAN)]
    pub ttl: f32,
    #[default(Priority::Normal)]
    pub priority: Priority,
}

#[fjage::message("org.arl.unet.phy.RxFrameNtf", perf = Inform, parent = DatagramNtf)]
pub struct RxFrameNtf {
    pub data: Option<Vec<u8>>,
    pub from: i32,
    pub to: i32,
    pub protocol: i32,
    #[default(f32::NAN)]
    pub ttl: f32,
    #[default(Priority::Normal)]
    pub priority: Priority,
    #[name("type")]
    #[default(1)]
    pub type_: i32,
    pub tx_start_time: Option<i64>,
    pub rx_start_time: Option<i64>,
    pub location: Option<Vec<f64>>,
    pub bits: i32,
    pub errors: Option<i32>,
    #[default(f32::NAN)]
    pub rssi: f32,
    #[default(f32::NAN)]
    pub cfo: f32,
    pub metrics: Option<Vec<f32>>,
    pub scheme_code: Option<String>,
    pub bytes: Option<Vec<u8>>,
}

#[fjage::message("org.arl.unet.phy.RxJanusFrameNtf", perf = Inform, parent = RxFrameNtf)]
pub struct RxJanusFrameNtf {
    pub data: Option<Vec<u8>>,
    pub from: i32,
    pub to: i32,
    pub protocol: i32,
    #[default(f32::NAN)]
    pub ttl: f32,
    #[default(Priority::Normal)]
    pub priority: Priority,
    #[name("type")]
    #[default(3)]
    pub type_: i32,
    pub tx_start_time: Option<i64>,
    pub rx_start_time: Option<i64>,
    pub location: Option<Vec<f64>>,
    pub bits: i32,
    pub errors: Option<i32>,
    #[default(f32::NAN)]
    pub rssi: f32,
    #[default(f32::NAN)]
    pub cfo: f32,
    pub metrics: Option<Vec<f32>>,
    pub scheme_code: Option<String>,
    pub bytes: Option<Vec<u8>>,
    #[name("classUserID")]
    pub class_user_id: i32,
    pub app_type: i32,
    pub app_data: i64,
    pub mobility: bool,
    pub can_forward: bool,
    pub tx_rx_flag: bool,
    pub reservation_duration: f32,
    pub repeat_interval: f32,
}

#[fjage::message("org.arl.unet.phy.RxSWiG1FrameNtf", perf = Inform, parent = RxFrameNtf)]
pub struct RxSWiG1FrameNtf {
    pub data: Option<Vec<u8>>,
    pub from: i32,
    pub to: i32,
    pub protocol: i32,
    #[default(f32::NAN)]
    pub ttl: f32,
    #[default(Priority::Normal)]
    pub priority: Priority,
    #[name("type")]
    #[default(3)]
    pub type_: i32,
    pub tx_start_time: Option<i64>,
    pub rx_start_time: Option<i64>,
    pub location: Option<Vec<f64>>,
    pub bits: i32,
    pub errors: Option<i32>,
    #[default(f32::NAN)]
    pub rssi: f32,
    #[default(f32::NAN)]
    pub cfo: f32,
    pub metrics: Option<Vec<f32>>,
    pub scheme_code: Option<String>,
    pub bytes: Option<Vec<u8>>,
    pub app_data: i64,
}

#[fjage::message("org.arl.unet.remote.RemoteMessageNtf", perf = Inform, parent = DatagramNtf)]
pub struct RemoteMessageNtf {
    pub data: Option<Vec<u8>>,
    pub from: i32,
    pub to: i32,
    pub protocol: i32,
    #[default(f32::NAN)]
    pub ttl: f32,
    #[default(Priority::Normal)]
    pub priority: Priority,
    #[default(String::from("application/octet-stream"))]
    pub mime_type: String,
}

#[fjage::message("org.arl.unet.remote.RemoteTextNtf", perf = Inform, parent = RemoteMessageNtf)]
pub struct RemoteTextNtf {
    pub data: Option<Vec<u8>>,
    pub from: i32,
    pub to: i32,
    pub protocol: i32,
    #[default(f32::NAN)]
    pub ttl: f32,
    #[default(Priority::Normal)]
    pub priority: Priority,
    #[default(String::from("application/x-chat"))]
    pub mime_type: String,
    pub text: Option<String>,
}

#[fjage::message("org.arl.unet.DatagramReq", perf = Request)]
pub struct DatagramReq {
    pub data: Option<Vec<u8>>,
    pub to: i32,
    pub from: i32,
    pub protocol: i32,
    pub reliability: Option<bool>,
    #[default(Robustness::Normal)]
    pub robustness: Robustness,
    #[default(f32::NAN)]
    pub ttl: f32,
    #[default(Priority::Normal)]
    pub priority: Priority,
    #[default(true)]
    pub shortcircuit: bool,
    pub route: Option<String>,
    pub progress: bool,
}

#[fjage::message("org.arl.unet.net.DatagramTraceReq", perf = Request, parent = DatagramReq)]
pub struct DatagramTraceReq {
    pub data: Option<Vec<u8>>,
    pub to: i32,
    pub from: i32,
    pub protocol: i32,
    pub reliability: Option<bool>,
    #[default(Robustness::Normal)]
    pub robustness: Robustness,
    #[default(f32::NAN)]
    pub ttl: f32,
    #[default(Priority::Normal)]
    pub priority: Priority,
    #[default(true)]
    pub shortcircuit: bool,
    pub route: Option<String>,
    pub progress: bool,
}

#[fjage::message("org.arl.unet.phy.TxFrameReq", perf = Request, parent = DatagramReq)]
pub struct TxFrameReq {
    pub data: Option<Vec<u8>>,
    pub to: i32,
    pub from: i32,
    pub protocol: i32,
    pub reliability: Option<bool>,
    #[default(Robustness::Normal)]
    pub robustness: Robustness,
    #[default(f32::NAN)]
    pub ttl: f32,
    #[default(Priority::Normal)]
    pub priority: Priority,
    #[default(true)]
    pub shortcircuit: bool,
    pub route: Option<String>,
    pub progress: bool,
    #[name("type")]
    #[default(1)]
    pub type_: i32,
    pub timestamped: bool,
    pub tx_start_time: Option<i64>,
    pub wakeup: bool,
}

#[fjage::message("org.arl.unet.phy.TxJanusFrameReq", perf = Request, parent = TxFrameReq)]
pub struct TxJanusFrameReq {
    pub data: Option<Vec<u8>>,
    pub to: i32,
    pub from: i32,
    pub protocol: i32,
    pub reliability: Option<bool>,
    #[default(Robustness::Normal)]
    pub robustness: Robustness,
    #[default(f32::NAN)]
    pub ttl: f32,
    #[default(Priority::Normal)]
    pub priority: Priority,
    #[default(true)]
    pub shortcircuit: bool,
    pub route: Option<String>,
    pub progress: bool,
    #[name("type")]
    #[default(3)]
    pub type_: i32,
    pub timestamped: bool,
    pub tx_start_time: Option<i64>,
    pub wakeup: bool,
    #[name("classUserID")]
    #[default(42)]
    pub class_user_id: i32,
    pub app_type: i32,
    pub app_data: i64,
    pub mobility: Option<bool>,
    pub can_forward: Option<bool>,
    #[default(true)]
    pub tx_rx_flag: bool,
    pub reservation_duration: f32,
    pub repeat_interval: f32,
}

#[fjage::message("org.arl.unet.phy.TxSWiG1FrameReq", perf = Request, parent = TxFrameReq)]
pub struct TxSWiG1FrameReq {
    pub data: Option<Vec<u8>>,
    pub to: i32,
    pub from: i32,
    pub protocol: i32,
    pub reliability: Option<bool>,
    #[default(Robustness::Normal)]
    pub robustness: Robustness,
    #[default(f32::NAN)]
    pub ttl: f32,
    #[default(Priority::Normal)]
    pub priority: Priority,
    #[default(true)]
    pub shortcircuit: bool,
    pub route: Option<String>,
    pub progress: bool,
    #[name("type")]
    #[default(3)]
    pub type_: i32,
    pub timestamped: bool,
    pub tx_start_time: Option<i64>,
    pub wakeup: bool,
    pub app_data: i64,
}

#[fjage::message("org.arl.unet.remote.RemoteMessageReq", perf = Request, parent = DatagramReq)]
pub struct RemoteMessageReq {
    pub data: Option<Vec<u8>>,
    pub to: i32,
    pub from: i32,
    pub protocol: i32,
    pub reliability: Option<bool>,
    #[default(Robustness::Normal)]
    pub robustness: Robustness,
    #[default(f32::NAN)]
    pub ttl: f32,
    #[default(Priority::Normal)]
    pub priority: Priority,
    #[default(true)]
    pub shortcircuit: bool,
    pub route: Option<String>,
    pub progress: bool,
    #[default(String::from("application/octet-stream"))]
    pub mime_type: String,
    pub remote_recipient: Option<String>,
    pub mailbox: Option<String>,
    pub message_class: Option<String>,
}

#[fjage::message("org.arl.unet.remote.RemoteExecReq", perf = Request, parent = RemoteMessageReq)]
pub struct RemoteExecReq {
    pub data: Option<Vec<u8>>,
    pub to: i32,
    pub from: i32,
    pub protocol: i32,
    pub reliability: Option<bool>,
    #[default(Robustness::Normal)]
    pub robustness: Robustness,
    #[default(f32::NAN)]
    pub ttl: f32,
    #[default(Priority::Normal)]
    pub priority: Priority,
    #[default(true)]
    pub shortcircuit: bool,
    pub route: Option<String>,
    pub progress: bool,
    #[default(String::from("application/x-command"))]
    pub mime_type: String,
    pub remote_recipient: Option<String>,
    pub mailbox: Option<String>,
    pub message_class: Option<String>,
    pub command: Option<String>,
    pub credentials: Option<String>,
}

#[fjage::message("org.arl.unet.remote.RemoteTextReq", perf = Request, parent = RemoteMessageReq)]
pub struct RemoteTextReq {
    pub data: Option<Vec<u8>>,
    pub to: i32,
    pub from: i32,
    pub protocol: i32,
    pub reliability: Option<bool>,
    #[default(Robustness::Normal)]
    pub robustness: Robustness,
    #[default(f32::NAN)]
    pub ttl: f32,
    #[default(Priority::Normal)]
    pub priority: Priority,
    #[default(true)]
    pub shortcircuit: bool,
    pub route: Option<String>,
    pub progress: bool,
    #[default(String::from("application/x-chat"))]
    pub mime_type: String,
    pub remote_recipient: Option<String>,
    pub mailbox: Option<String>,
    pub message_class: Option<String>,
    pub text: Option<String>,
}

#[fjage::message("org.arl.unet.DatagramTransmissionNtf", perf = Inform)]
pub struct DatagramTransmissionNtf {
    #[default(-1)]
    pub to: i32,
}

#[fjage::message("org.arl.unet.phy.TxFrameNtf", perf = Inform, parent = DatagramTransmissionNtf)]
pub struct TxFrameNtf {
    #[default(-1)]
    pub to: i32,
    pub tx_start_time: Option<i64>,
    #[name("type")]
    #[default(-1)]
    pub type_: i32,
    pub location: Option<Vec<f64>>,
}

#[fjage::message("org.arl.unet.FailureNtf", perf = Failure)]
pub struct FailureNtf {
    pub reason: Option<String>,
}

#[fjage::message("org.arl.unet.ParamChangeNtf", perf = Inform)]
pub struct ParamChangeNtf {
    pub param_values: std::collections::BTreeMap<String, fjage::Value>,
    pub readonly: Vec<String>,
    #[default(-1)]
    pub index: i32,
}

#[fjage::message("org.arl.unet.ProgressNtf", perf = Inform)]
pub struct ProgressNtf {
    pub peer: i32,
    pub transferred: i64,
    pub total: i64,
    pub incoming: bool,
    pub filename: Option<String>,
}

#[fjage::message("org.arl.unet.RefuseRsp", perf = Refuse)]
pub struct RefuseRsp {
    pub reason: Option<String>,
}

#[fjage::message("org.arl.unet.SystemNtf", perf = Inform)]
pub struct SystemNtf {
    #[default(String::from("WARNING"))]
    pub level: String,
    pub description: Option<String>,
    pub details: fjage::Value,
}

#[fjage::message("org.arl.unet.TestReportNtf", perf = Inform)]
pub struct TestReportNtf {
    pub report: Option<Vec<String>>,
    #[default(true)]
    pub pass: bool,
}

#[fjage::message("org.arl.unet.addr.AddressAllocReq", perf = Request)]
pub struct AddressAllocReq {
    pub name: Option<String>,
    pub address_size: Option<i32>,
}

#[fjage::message("org.arl.unet.addr.AddressAllocRsp", perf = Inform)]
pub struct AddressAllocRsp {
    #[default(-1)]
    pub address: i32,
}

#[fjage::message("org.arl.unet.addr.AddressResolutionReq", perf = Request)]
pub struct AddressResolutionReq {
    pub name: Option<String>,
}

#[fjage::message("org.arl.unet.addr.AddressResolutionRsp", perf = Inform)]
pub struct AddressResolutionRsp {
    #[default(-1)]
    pub address: i32,
    pub name: Option<String>,
}

#[fjage::message("org.arl.unet.bb.BasebandSignal", perf = Inform)]
pub struct BasebandSignal {
    pub signal: Option<fjage::FloatArray>,
    #[default(-1.0_f32)]
    pub fc: f32,
    #[default(-1.0_f32)]
    pub fs: f32,
    #[default(1)]
    pub channels: i32,
    pub preamble: i32,
}

#[fjage::message("org.arl.unet.bb.RxBasebandSignalNtf", perf = Inform, parent = BasebandSignal)]
pub struct RxBasebandSignalNtf {
    pub signal: Option<fjage::FloatArray>,
    #[default(-1.0_f32)]
    pub fc: f32,
    #[default(-1.0_f32)]
    pub fs: f32,
    #[default(1)]
    pub channels: i32,
    pub preamble: i32,
    pub rx_start_time: Option<i64>,
    pub location: Option<Vec<f64>>,
    #[default(f32::NAN)]
    pub rssi: f32,
    pub preamble_length: i32,
}

#[fjage::message("org.arl.unet.bb.TxBasebandSignalReq", perf = Request, parent = BasebandSignal)]
pub struct TxBasebandSignalReq {
    pub signal: Option<fjage::FloatArray>,
    #[default(-1.0_f32)]
    pub fc: f32,
    #[default(-1.0_f32)]
    pub fs: f32,
    #[default(1)]
    pub channels: i32,
    pub preamble: i32,
    pub tx_start_time: Option<i64>,
    pub wakeup: bool,
    pub power_level: Option<f32>,
}

#[fjage::message("org.arl.unet.phy.SignalToFrameReq", perf = Request, parent = BasebandSignal)]
pub struct SignalToFrameReq {
    pub signal: Option<fjage::FloatArray>,
    #[default(-1.0_f32)]
    pub fc: f32,
    #[default(-1.0_f32)]
    pub fs: f32,
    #[default(1)]
    pub channels: i32,
    pub preamble: i32,
    pub rx_start_time: Option<i64>,
    pub location: Option<Vec<f64>>,
    #[default(f32::NAN)]
    pub rssi: f32,
    pub preamble_length: i32,
}

#[fjage::message("org.arl.unet.bb.DetectionNtf", perf = Inform)]
pub struct DetectionNtf {
    pub capture_start_time: Option<i64>,
    pub rx_start_time: Option<i64>,
    pub rx_duration: Option<i32>,
    #[default(-1)]
    pub preamble: i32,
    pub detector: f32,
}

#[fjage::message("org.arl.unet.bb.GetPreambleSignalReq", perf = Request)]
pub struct GetPreambleSignalReq {
    #[default(-1)]
    pub preamble: i32,
}

#[fjage::message("org.arl.unet.bb.RecordBasebandSignalReq", perf = Request)]
pub struct RecordBasebandSignalReq {
    pub rec_start_time: Option<i64>,
    pub rec_length: Option<i32>,
}

#[fjage::message("org.arl.unet.bb.TxEndNtf", perf = Inform)]
pub struct TxEndNtf {
    pub tx_start_time: Option<i64>,
    #[default(-1)]
    pub preamble: i32,
    pub location: Option<Vec<f64>>,
}

#[fjage::message("org.arl.unet.bb.TxStartNtf", perf = Inform)]
pub struct TxStartNtf {
    pub tx_start_time: Option<i64>,
    pub tx_duration: Option<i32>,
    #[default(-1)]
    pub preamble: i32,
}

#[fjage::message("org.arl.unet.device.PMMSleepReq", perf = Request)]
pub struct PMMSleepReq {
    pub wake_on_acoustic: bool,
    #[name("wakeOnGPIO")]
    pub wake_on_gpio: bool,
}

#[fjage::message("org.arl.unet.link.LinkActivityNtf", perf = Inform)]
pub struct LinkActivityNtf {
    #[default(-1)]
    pub peer: i32,
    pub activity: Option<LinkActivity>,
    pub duration: f32,
}

#[fjage::message("org.arl.unet.link.LinkPerformanceNtf", perf = Inform)]
pub struct LinkPerformanceNtf {
    pub to: i32,
    pub scheme_code: Option<String>,
    pub power_level: Option<i32>,
    pub bits: i32,
    pub errors: Option<Vec<i32>>,
    pub rssi: Option<Vec<f32>>,
}

#[fjage::message("org.arl.unet.link.LinkSchemeNtf", perf = Inform)]
pub struct LinkSchemeNtf {
    pub to: i32,
    pub scheme_code: Option<String>,
    pub power_level: Option<i32>,
    #[name("type")]
    #[default(2)]
    pub type_: i32,
}

#[fjage::message("org.arl.unet.link.LinkSchemeReq", perf = Request)]
pub struct LinkSchemeReq {
    #[default(-1)]
    pub to: i32,
    pub scheme_code: Option<String>,
    pub power_level: Option<i32>,
    pub test: i32,
    pub rx_only: bool,
}

#[fjage::message("org.arl.unet.link.LinkStatusNtf", perf = Inform)]
pub struct LinkStatusNtf {
    pub to: i32,
    pub up: Option<bool>,
    pub quality: Option<f32>,
}

#[fjage::message("org.arl.unet.link.LinkTuneReq", perf = Request)]
pub struct LinkTuneReq {
    #[default(-1)]
    pub to: i32,
    pub inbound: bool,
    #[default(3)]
    pub candidates: i32,
    pub frames: i32,
}

#[fjage::message("org.arl.unet.link.PredictPerformanceNtf", perf = Inform)]
pub struct PredictPerformanceNtf {
    pub to: i32,
    pub scheme_code: Option<String>,
    #[default(f64::NAN)]
    pub ber: f64,
    #[default(f64::NAN)]
    pub ber_sigma: f64,
    pub valid: bool,
    #[default(f64::NAN)]
    pub age: f64,
    pub fec: Option<String>,
    pub fec_ok: bool,
}

#[fjage::message("org.arl.unet.link.PredictPerformanceReq", perf = Request)]
pub struct PredictPerformanceReq {
    #[default(-1)]
    pub to: i32,
    pub scheme_code: Option<String>,
}

#[fjage::message("org.arl.unet.link.ProbeReq", perf = Request)]
pub struct ProbeReq {
    #[default(-1)]
    pub to: i32,
    pub delay: i32,
    pub power_level: Option<i32>,
}

#[fjage::message("org.arl.unet.localization.BeaconReq", perf = Request)]
pub struct BeaconReq {
    #[name("type")]
    pub type_: i32,
    pub to: i32,
    pub tx_location: bool,
    pub data: Option<Vec<u8>>,
}

#[fjage::message("org.arl.unet.localization.BearingNtf", perf = Inform)]
pub struct BearingNtf {
    pub azimuth: Option<f64>,
    pub elevation: Option<f64>,
    pub world_azimuth: Option<f64>,
    pub world_elevation: Option<f64>,
    pub rx_start_time: Option<i64>,
    pub pitch: Option<f64>,
    pub roll: Option<f64>,
    pub yaw: Option<f64>,
    pub location: Option<Vec<f64>>,
}

#[fjage::message("org.arl.unet.localization.InterrogationNtf", perf = Inform)]
pub struct InterrogationNtf {
    pub from: i32,
    pub to: i32,
    #[name("type")]
    pub type_: i32,
    pub rx_start_time: i64,
    pub data: Option<Vec<u8>>,
    pub responded: bool,
}

#[fjage::message("org.arl.unet.localization.PeerLocationNtf", perf = Inform)]
pub struct PeerLocationNtf {
    #[default(-1)]
    pub peer: i32,
    #[list]
    pub peer_location: Option<Vec<f64>>,
    pub rx_start_time: Option<i64>,
    #[list]
    pub location: Option<Vec<f64>>,
}

#[fjage::message("org.arl.unet.localization.RangeNtf", perf = Inform)]
pub struct RangeNtf {
    pub from: i32,
    pub to: i32,
    pub rx_start_time: Option<i64>,
    pub range: Option<f32>,
    pub offset: Option<i64>,
    pub location: Option<Vec<f64>>,
    pub peer_location: Option<Vec<f64>>,
    pub data: Option<Vec<u8>>,
}

#[fjage::message("org.arl.unet.localization.RangeReq", perf = Request)]
pub struct RangeReq {
    #[default(-1)]
    pub to: i32,
    pub request_location: bool,
    pub data: Option<Vec<u8>>,
}

#[fjage::message("org.arl.unet.localization.RespondReq", perf = Request)]
pub struct RespondReq {
    pub to: i32,
    #[name("type")]
    pub type_: i32,
    pub rx_start_time: i64,
    pub data: Option<Vec<u8>>,
}

#[fjage::message("org.arl.unet.mac.ReservationAcceptReq", perf = Request)]
pub struct ReservationAcceptReq {
    pub id: Option<String>,
    pub payload: Option<Vec<u8>>,
}

#[fjage::message("org.arl.unet.mac.ReservationCancelReq", perf = Request)]
pub struct ReservationCancelReq {
    pub id: Option<String>,
}

#[fjage::message("org.arl.unet.mac.ReservationNtf", perf = Inform)]
pub struct ReservationNtf {
    pub id: Option<String>,
    pub duration: f32,
    pub start_time: Option<i64>,
}

#[fjage::message("org.arl.unet.mac.ReservationReq", perf = Request)]
pub struct ReservationReq {
    pub to: i32,
    pub duration: f32,
    pub payload: Option<Vec<u8>>,
    pub reliable: bool,
    pub ttl: Option<f32>,
    #[default(Priority::Normal)]
    pub priority: Priority,
    pub start_time: Option<i64>,
}

#[fjage::message("org.arl.unet.mac.ReservationRsp", perf = Agree)]
pub struct ReservationRsp {
    pub estimated_start_time: Option<i64>,
}

#[fjage::message("org.arl.unet.mac.ReservationStatusNtf", perf = Inform)]
pub struct ReservationStatusNtf {
    pub to: i32,
    #[default(-1)]
    pub from: i32,
    pub status: Option<ReservationStatus>,
    pub payload: Option<Vec<u8>>,
}

#[fjage::message("org.arl.unet.mac.TxAckReq", perf = Request)]
pub struct TxAckReq {
    #[name("requestID")]
    pub request_id: Option<String>,
    pub payload: Option<Vec<u8>>,
}

#[fjage::message("org.arl.unet.net.GetRouteReq", perf = Request)]
pub struct GetRouteReq {
    #[default(-1)]
    pub to: i32,
    pub uuid: Option<String>,
    pub all: bool,
}

#[fjage::message("org.arl.unet.net.RouteDiscoveryNtf", perf = Inform)]
pub struct RouteDiscoveryNtf {
    pub to: i32,
    #[default(-1)]
    pub next_hop: i32,
    pub link: Option<fjage::AgentID>,
    #[default(true)]
    pub reliability: bool,
    pub hops: i32,
    #[list]
    pub route: Option<Vec<i32>>,
}

#[fjage::message("org.arl.unet.net.RouteDiscoveryReq", perf = Request)]
pub struct RouteDiscoveryReq {
    #[default(-1)]
    pub to: i32,
    #[default(3)]
    pub max_hops: i32,
    #[default(3)]
    pub count: i32,
    #[default(20.0_f32)]
    pub interval: f32,
}

#[fjage::message("org.arl.unet.net.RouteInfo", perf = Inform)]
pub struct RouteInfo {
    pub op: Option<RouteInfoOperation>,
    pub uuid: Option<String>,
    pub to: Option<i32>,
    pub next_hop: Option<i32>,
    pub link: Option<fjage::AgentID>,
    pub reliability: Option<bool>,
    pub hops: Option<i32>,
    pub data_rate: Option<f32>,
    #[name("MTU")]
    pub mtu: Option<i32>,
    #[name("RTU")]
    pub rtu: Option<i32>,
    pub metric: Option<f32>,
    pub enabled: Option<bool>,
    pub auto: Option<bool>,
    pub poll: Option<f32>,
}

#[fjage::message("org.arl.unet.net.EditRouteReq", perf = Request, parent = RouteInfo)]
pub struct EditRouteReq {
    pub op: Option<RouteInfoOperation>,
    pub uuid: Option<String>,
    pub to: Option<i32>,
    pub next_hop: Option<i32>,
    pub link: Option<fjage::AgentID>,
    pub reliability: Option<bool>,
    pub hops: Option<i32>,
    pub data_rate: Option<f32>,
    #[name("MTU")]
    pub mtu: Option<i32>,
    #[name("RTU")]
    pub rtu: Option<i32>,
    pub metric: Option<f32>,
    pub enabled: Option<bool>,
    pub auto: Option<bool>,
    pub poll: Option<f32>,
}

#[fjage::message("org.arl.unet.net.RouteChangeNtf", perf = Inform, parent = RouteInfo)]
pub struct RouteChangeNtf {
    pub op: Option<RouteInfoOperation>,
    pub uuid: Option<String>,
    pub to: Option<i32>,
    pub next_hop: Option<i32>,
    pub link: Option<fjage::AgentID>,
    pub reliability: Option<bool>,
    pub hops: Option<i32>,
    pub data_rate: Option<f32>,
    #[name("MTU")]
    pub mtu: Option<i32>,
    #[name("RTU")]
    pub rtu: Option<i32>,
    pub metric: Option<f32>,
    pub enabled: Option<bool>,
    pub auto: Option<bool>,
    pub poll: Option<f32>,
}

#[fjage::message("org.arl.unet.net.RouteRsp", perf = Inform, parent = RouteInfo)]
pub struct RouteRsp {
    pub op: Option<RouteInfoOperation>,
    pub uuid: Option<String>,
    pub to: Option<i32>,
    pub next_hop: Option<i32>,
    pub link: Option<fjage::AgentID>,
    pub reliability: Option<bool>,
    pub hops: Option<i32>,
    pub data_rate: Option<f32>,
    #[name("MTU")]
    pub mtu: Option<i32>,
    #[name("RTU")]
    pub rtu: Option<i32>,
    pub metric: Option<f32>,
    pub enabled: Option<bool>,
    pub auto: Option<bool>,
    pub poll: Option<f32>,
}

#[fjage::message("org.arl.unet.net.RouteTraceNtf", perf = Inform)]
pub struct RouteTraceNtf {
    #[default(-1)]
    pub to: i32,
    #[list]
    pub trace: Option<Vec<i32>>,
}

#[fjage::message("org.arl.unet.net.RouteTraceReq", perf = Request)]
pub struct RouteTraceReq {
    #[default(-1)]
    pub to: i32,
}

#[fjage::message("org.arl.unet.phy.BadFrameNtf", perf = Inform)]
pub struct BadFrameNtf {
    pub rx_start_time: Option<i64>,
    pub location: Option<Vec<f64>>,
    pub bytes: Option<Vec<u8>>,
    pub metrics: Option<Vec<f32>>,
    #[name("type")]
    #[default(-1)]
    pub type_: i32,
    #[default(f32::NAN)]
    pub rssi: f32,
    pub scheme_code: Option<String>,
}

#[fjage::message("org.arl.unet.phy.FecDecodeReq", perf = Request)]
pub struct FecDecodeReq {
    #[name("type")]
    #[default(2)]
    pub type_: i32,
    pub rx_start_time: Option<i64>,
    pub location: Option<Vec<f64>>,
    #[default(f32::NAN)]
    pub rssi: f32,
    pub metrics: Option<Vec<f32>>,
}

#[fjage::message("org.arl.unet.phy.FrameToSignalReq", perf = Request)]
pub struct FrameToSignalReq {
    pub data: Option<Vec<u8>>,
    pub bytes: Option<Vec<u8>>,
    pub to: i32,
    pub from: i32,
    pub protocol: i32,
    #[name("type")]
    #[default(1)]
    pub type_: i32,
}

#[fjage::message("org.arl.unet.phy.RxFrameStartNtf", perf = Inform)]
pub struct RxFrameStartNtf {
    pub rx_start_time: Option<i64>,
    pub rx_duration: Option<i32>,
    #[name("type")]
    #[default(-1)]
    pub type_: i32,
    pub detector: f32,
}

#[fjage::message("org.arl.unet.phy.TxFrameStartNtf", perf = Inform)]
pub struct TxFrameStartNtf {
    pub tx_start_time: Option<i64>,
    pub tx_duration: Option<i32>,
    #[name("type")]
    #[default(-1)]
    pub type_: i32,
    #[default(-1)]
    pub to: i32,
}

#[fjage::message("org.arl.unet.remote.RemoteFileGetReq", perf = Request)]
pub struct RemoteFileGetReq {
    #[default(-1)]
    pub to: i32,
    pub filename: Option<String>,
    pub local_filename: Option<String>,
    pub credentials: Option<String>,
    pub progress: bool,
    #[default(true)]
    pub resume: bool,
    #[default(Priority::Normal)]
    pub priority: Priority,
}

#[fjage::message("org.arl.unet.remote.RemoteFileNtf", perf = Inform)]
pub struct RemoteFileNtf {
    #[default(-1)]
    pub from: i32,
    pub data: Option<Vec<u8>>,
    pub filename: Option<String>,
    #[default(f32::NAN)]
    pub transfer_duration: f32,
}

#[fjage::message("org.arl.unet.remote.RemoteFilePutReq", perf = Request)]
pub struct RemoteFilePutReq {
    #[default(-1)]
    pub to: i32,
    pub data: Option<Vec<u8>>,
    pub filename: Option<String>,
    pub local_filename: Option<String>,
    #[default(true)]
    pub resume: bool,
    pub progress: bool,
    pub credentials: Option<String>,
    #[default(Priority::Normal)]
    pub priority: Priority,
}

#[fjage::message("org.arl.unet.scheduler.AboutToSleepNtf", perf = Inform)]
pub struct AboutToSleepNtf {
    pub scheduled_next_wakeup_time: i64,
}

#[fjage::message("org.arl.unet.scheduler.AddScheduledTaskReq", perf = Request)]
pub struct AddScheduledTaskReq {
    pub scheduler: Option<String>,
    #[default(String::from("*"))]
    pub minute: String,
    #[default(String::from("*"))]
    pub hour: String,
    #[default(String::from("*"))]
    pub date: String,
    #[default(String::from("*"))]
    pub month: String,
    #[default(String::from("*"))]
    pub year: String,
    #[default(String::from("*"))]
    pub day: String,
    pub cmd: Option<String>,
    pub shell: Option<String>,
    #[default(true)]
    pub persist: bool,
    #[default(true)]
    pub repeat: bool,
}

#[fjage::message("org.arl.unet.scheduler.GetScheduleReq", perf = Request)]
pub struct GetScheduleReq {
}

#[fjage::message("org.arl.unet.scheduler.RemoveScheduledTaskReq", perf = Request)]
pub struct RemoveScheduledTaskReq {
    pub id: Option<String>,
}

#[fjage::message("org.arl.unet.scheduler.ScheduledTaskRsp", perf = Inform)]
pub struct ScheduledTaskRsp {
    pub tasks: Vec<fjage::Value>,
}

#[fjage::message("org.arl.unet.scheduler.SleepReq", perf = Request)]
pub struct SleepReq {
}

#[fjage::message("org.arl.unet.scheduler.StayAwakeReq", perf = Request)]
pub struct StayAwakeReq {
    pub seconds: i32,
}

#[fjage::message("org.arl.unet.scheduler.WakeFromSleepNtf", perf = Inform)]
pub struct WakeFromSleepNtf {
}

#[fjage::message("org.arl.unet.utils.SpeedTestReq", perf = Request)]
pub struct SpeedTestReq {
    #[default(-1)]
    pub to: i32,
    pub count: i32,
}

pub fn register_messages() {
    fjage::Gateway::register_message::<AbnormalTerminationNtf>();
    fjage::Gateway::register_message::<AgentStartNtf>();
    fjage::Gateway::register_message::<AgentTerminationNtf>();
    fjage::Gateway::register_message::<RemoteSuccessNtf>();
    fjage::Gateway::register_message::<RemoteFailureNtf>();
    fjage::Gateway::register_message::<RxFrameNtf>();
    fjage::Gateway::register_message::<RxJanusFrameNtf>();
    fjage::Gateway::register_message::<RxSWiG1FrameNtf>();
    fjage::Gateway::register_message::<RemoteMessageNtf>();
    fjage::Gateway::register_message::<RemoteTextNtf>();
    fjage::Gateway::register_message::<DatagramTraceReq>();
    fjage::Gateway::register_message::<TxFrameReq>();
    fjage::Gateway::register_message::<TxJanusFrameReq>();
    fjage::Gateway::register_message::<TxSWiG1FrameReq>();
    fjage::Gateway::register_message::<RemoteMessageReq>();
    fjage::Gateway::register_message::<RemoteExecReq>();
    fjage::Gateway::register_message::<RemoteTextReq>();
    fjage::Gateway::register_message::<TxFrameNtf>();
    fjage::Gateway::register_message::<RxBasebandSignalNtf>();
    fjage::Gateway::register_message::<TxBasebandSignalReq>();
    fjage::Gateway::register_message::<SignalToFrameReq>();
    fjage::Gateway::register_message::<EditRouteReq>();
    fjage::Gateway::register_message::<RouteChangeNtf>();
    fjage::Gateway::register_message::<RouteRsp>();
}

#[cfg(test)]
mod tests {
    use super::*;
    use fjage::Message;

    fn survives<T: Message + Default + std::fmt::Debug>() {
        let msg = T::default();
        let decoded = T::decode(&msg.encode()).expect("a message decodes from its own encoding");
        assert_eq!(format!("{decoded:?}"), format!("{msg:?}"));
    }

    #[test]
    fn every_message_survives_encoding() {
        survives::<AgentLifecycleNtf>();
        survives::<AbnormalTerminationNtf>();
        survives::<AgentStartNtf>();
        survives::<AgentTerminationNtf>();
        survives::<CancelReq>();
        survives::<CapabilityListRsp>();
        survives::<CapabilityReq>();
        survives::<ClearReq>();
        survives::<DatagramDeliveryNtf>();
        survives::<RemoteSuccessNtf>();
        survives::<DatagramFailureNtf>();
        survives::<RemoteFailureNtf>();
        survives::<DatagramNtf>();
        survives::<RxFrameNtf>();
        survives::<RxJanusFrameNtf>();
        survives::<RxSWiG1FrameNtf>();
        survives::<RemoteMessageNtf>();
        survives::<RemoteTextNtf>();
        survives::<DatagramReq>();
        survives::<DatagramTraceReq>();
        survives::<TxFrameReq>();
        survives::<TxJanusFrameReq>();
        survives::<TxSWiG1FrameReq>();
        survives::<RemoteMessageReq>();
        survives::<RemoteExecReq>();
        survives::<RemoteTextReq>();
        survives::<DatagramTransmissionNtf>();
        survives::<TxFrameNtf>();
        survives::<FailureNtf>();
        survives::<ParamChangeNtf>();
        survives::<ProgressNtf>();
        survives::<RefuseRsp>();
        survives::<SystemNtf>();
        survives::<TestReportNtf>();
        survives::<AddressAllocReq>();
        survives::<AddressAllocRsp>();
        survives::<AddressResolutionReq>();
        survives::<AddressResolutionRsp>();
        survives::<BasebandSignal>();
        survives::<RxBasebandSignalNtf>();
        survives::<TxBasebandSignalReq>();
        survives::<SignalToFrameReq>();
        survives::<DetectionNtf>();
        survives::<GetPreambleSignalReq>();
        survives::<RecordBasebandSignalReq>();
        survives::<TxEndNtf>();
        survives::<TxStartNtf>();
        survives::<PMMSleepReq>();
        survives::<LinkActivityNtf>();
        survives::<LinkPerformanceNtf>();
        survives::<LinkSchemeNtf>();
        survives::<LinkSchemeReq>();
        survives::<LinkStatusNtf>();
        survives::<LinkTuneReq>();
        survives::<PredictPerformanceNtf>();
        survives::<PredictPerformanceReq>();
        survives::<ProbeReq>();
        survives::<BeaconReq>();
        survives::<BearingNtf>();
        survives::<InterrogationNtf>();
        survives::<PeerLocationNtf>();
        survives::<RangeNtf>();
        survives::<RangeReq>();
        survives::<RespondReq>();
        survives::<ReservationAcceptReq>();
        survives::<ReservationCancelReq>();
        survives::<ReservationNtf>();
        survives::<ReservationReq>();
        survives::<ReservationRsp>();
        survives::<ReservationStatusNtf>();
        survives::<TxAckReq>();
        survives::<GetRouteReq>();
        survives::<RouteDiscoveryNtf>();
        survives::<RouteDiscoveryReq>();
        survives::<RouteInfo>();
        survives::<EditRouteReq>();
        survives::<RouteChangeNtf>();
        survives::<RouteRsp>();
        survives::<RouteTraceNtf>();
        survives::<RouteTraceReq>();
        survives::<BadFrameNtf>();
        survives::<FecDecodeReq>();
        survives::<FrameToSignalReq>();
        survives::<RxFrameStartNtf>();
        survives::<TxFrameStartNtf>();
        survives::<RemoteFileGetReq>();
        survives::<RemoteFileNtf>();
        survives::<RemoteFilePutReq>();
        survives::<AboutToSleepNtf>();
        survives::<AddScheduledTaskReq>();
        survives::<GetScheduleReq>();
        survives::<RemoveScheduledTaskReq>();
        survives::<ScheduledTaskRsp>();
        survives::<SleepReq>();
        survives::<StayAwakeReq>();
        survives::<WakeFromSleepNtf>();
        survives::<SpeedTestReq>();
    }

    #[test]
    fn every_list_field_is_sent_as_a_list() {
        let msg = PeerLocationNtf { peer_location: Some(vec![1.0, 2.0]), ..Default::default() };
        assert!(matches!(msg.encode().get("peerLocation"), Some(fjage::Value::List(_))));
        let msg = PeerLocationNtf { location: Some(vec![1.0, 2.0]), ..Default::default() };
        assert!(matches!(msg.encode().get("location"), Some(fjage::Value::List(_))));
        let msg = RouteDiscoveryNtf { route: Some(vec![1, 2]), ..Default::default() };
        assert!(matches!(msg.encode().get("route"), Some(fjage::Value::List(_))));
        let msg = RouteTraceNtf { trace: Some(vec![1, 2]), ..Default::default() };
        assert!(matches!(msg.encode().get("trace"), Some(fjage::Value::List(_))));
    }
}
