/* This is an automatically generated file. Do not edit. */

#ifndef UNETSOCKET_MESSAGES_HPP
#define UNETSOCKET_MESSAGES_HPP

#include <fjage.hpp>

#include <cstdint>
#include <cstring>
#include <limits>
#include <optional>
#include <string>
#include <vector>

namespace unetsocket {

enum class LinkActivity { TX, RX };

inline const char *toString(LinkActivity value) {
  switch (value) {
  case LinkActivity::TX:
    return "TX";
  case LinkActivity::RX:
    return "RX";
  }
  return "";
}

inline bool fromString(const char *name, LinkActivity &value) {
  for (LinkActivity known : {LinkActivity::TX, LinkActivity::RX}) {
    if (std::strcmp(name, toString(known)) == 0) {
      value = known;
      return true;
    }
  }
  return false;
}

enum class Priority { URGENT, HIGH, NORMAL, LOW, IDLE };

inline const char *toString(Priority value) {
  switch (value) {
  case Priority::URGENT:
    return "URGENT";
  case Priority::HIGH:
    return "HIGH";
  case Priority::NORMAL:
    return "NORMAL";
  case Priority::LOW:
    return "LOW";
  case Priority::IDLE:
    return "IDLE";
  }
  return "";
}

inline bool fromString(const char *name, Priority &value) {
  for (Priority known : {Priority::URGENT, Priority::HIGH, Priority::NORMAL, Priority::LOW, Priority::IDLE}) {
    if (std::strcmp(name, toString(known)) == 0) {
      value = known;
      return true;
    }
  }
  return false;
}

enum class ReservationStatus { START, END, FAILURE, CANCEL, REQUEST };

inline const char *toString(ReservationStatus value) {
  switch (value) {
  case ReservationStatus::START:
    return "START";
  case ReservationStatus::END:
    return "END";
  case ReservationStatus::FAILURE:
    return "FAILURE";
  case ReservationStatus::CANCEL:
    return "CANCEL";
  case ReservationStatus::REQUEST:
    return "REQUEST";
  }
  return "";
}

inline bool fromString(const char *name, ReservationStatus &value) {
  for (ReservationStatus known : {ReservationStatus::START, ReservationStatus::END, ReservationStatus::FAILURE, ReservationStatus::CANCEL, ReservationStatus::REQUEST}) {
    if (std::strcmp(name, toString(known)) == 0) {
      value = known;
      return true;
    }
  }
  return false;
}

enum class Robustness { ROBUST, NORMAL };

inline const char *toString(Robustness value) {
  switch (value) {
  case Robustness::ROBUST:
    return "ROBUST";
  case Robustness::NORMAL:
    return "NORMAL";
  }
  return "";
}

inline bool fromString(const char *name, Robustness &value) {
  for (Robustness known : {Robustness::ROBUST, Robustness::NORMAL}) {
    if (std::strcmp(name, toString(known)) == 0) {
      value = known;
      return true;
    }
  }
  return false;
}

enum class RouteInfoOperation { CREATE, CHANGE, DELETE_ };

inline const char *toString(RouteInfoOperation value) {
  switch (value) {
  case RouteInfoOperation::CREATE:
    return "CREATE";
  case RouteInfoOperation::CHANGE:
    return "CHANGE";
  case RouteInfoOperation::DELETE_:
    return "DELETE";
  }
  return "";
}

inline bool fromString(const char *name, RouteInfoOperation &value) {
  for (RouteInfoOperation known : {RouteInfoOperation::CREATE, RouteInfoOperation::CHANGE, RouteInfoOperation::DELETE_}) {
    if (std::strcmp(name, toString(known)) == 0) {
      value = known;
      return true;
    }
  }
  return false;
}

struct AgentLifecycleNtf : fjage::Message {
  std::optional<std::string> agentClassName;
  std::optional<std::string> containerName;
  FJAGE_MESSAGE(AgentLifecycleNtf, "org.arl.unet.AgentLifecycleNtf", fjage::Performative::INFORM, agentClassName, containerName)
};

struct AbnormalTerminationNtf : AgentLifecycleNtf {
  // exception is not a member: its value can be of any type, and is read by name from a fjage::GenericMessage
  FJAGE_CHILD_MESSAGE(AbnormalTerminationNtf, AgentLifecycleNtf, "org.arl.unet.AbnormalTerminationNtf", fjage::Performative::INFORM)
};

struct AgentStartNtf : AgentLifecycleNtf {
  std::optional<std::vector<std::string>> services;
  FJAGE_CHILD_MESSAGE(AgentStartNtf, AgentLifecycleNtf, "org.arl.unet.AgentStartNtf", fjage::Performative::INFORM, services)
};

struct AgentTerminationNtf : AgentLifecycleNtf {
  FJAGE_CHILD_MESSAGE(AgentTerminationNtf, AgentLifecycleNtf, "org.arl.unet.AgentTerminationNtf", fjage::Performative::INFORM)
};

struct CancelReq : fjage::Message {
  std::optional<std::string> id;
  FJAGE_MESSAGE(CancelReq, "org.arl.unet.CancelReq", fjage::Performative::REQUEST, id)
};

struct CapabilityListRsp : fjage::Message {
  std::vector<std::string> capSet;
  FJAGE_MESSAGE(CapabilityListRsp, "org.arl.unet.CapabilityListRsp", fjage::Performative::INFORM, capSet)
};

struct CapabilityReq : fjage::Message {
  std::optional<std::string> cap;
  FJAGE_MESSAGE(CapabilityReq, "org.arl.unet.CapabilityReq", fjage::Performative::QUERY_IF, cap)
};

struct ClearReq : fjage::Message {
  FJAGE_MESSAGE(ClearReq, "org.arl.unet.ClearReq", fjage::Performative::REQUEST)
};

struct DatagramDeliveryNtf : fjage::Message {
  FJAGE_MESSAGE(DatagramDeliveryNtf, "org.arl.unet.DatagramDeliveryNtf", fjage::Performative::INFORM)
};

struct RemoteSuccessNtf : DatagramDeliveryNtf {
  FJAGE_CHILD_MESSAGE(RemoteSuccessNtf, DatagramDeliveryNtf, "org.arl.unet.remote.RemoteSuccessNtf", fjage::Performative::INFORM)
};

struct DatagramFailureNtf : fjage::Message {
  FJAGE_MESSAGE(DatagramFailureNtf, "org.arl.unet.DatagramFailureNtf", fjage::Performative::INFORM)
};

struct RemoteFailureNtf : DatagramFailureNtf {
  std::optional<std::string> reason;
  FJAGE_CHILD_MESSAGE(RemoteFailureNtf, DatagramFailureNtf, "org.arl.unet.remote.RemoteFailureNtf", fjage::Performative::INFORM, reason)
};

struct DatagramNtf : fjage::Message {
  std::optional<std::vector<uint8_t>> data;
  int32_t from = 0;
  int32_t to = 0;
  int32_t protocol = 0;
  float ttl = std::numeric_limits<float>::quiet_NaN();
  Priority priority = Priority::NORMAL;
  FJAGE_MESSAGE(DatagramNtf, "org.arl.unet.DatagramNtf", fjage::Performative::INFORM, data, from, to, protocol, ttl, priority)
};

struct RxFrameNtf : DatagramNtf {
  int32_t type = 1;
  std::optional<int64_t> txStartTime;
  std::optional<int64_t> rxStartTime;
  std::optional<std::vector<double>> location;
  int32_t bits = 0;
  std::optional<int32_t> errors;
  float rssi = std::numeric_limits<float>::quiet_NaN();
  float cfo = std::numeric_limits<float>::quiet_NaN();
  std::optional<std::vector<float>> metrics;
  std::optional<std::string> schemeCode;
  std::optional<std::vector<uint8_t>> bytes;
  FJAGE_CHILD_MESSAGE(RxFrameNtf, DatagramNtf, "org.arl.unet.phy.RxFrameNtf", fjage::Performative::INFORM, type, txStartTime, rxStartTime, location, bits, errors, rssi, cfo, metrics, schemeCode, bytes)
};

namespace detail {
struct RxJanusFrameNtfDefaults : RxFrameNtf {
  RxJanusFrameNtfDefaults() {
    type = 3;
  }
};
} // namespace detail

struct RxJanusFrameNtf : detail::RxJanusFrameNtfDefaults {
  int32_t classUserID = 0;
  int32_t appType = 0;
  int64_t appData = 0;
  bool mobility = false;
  bool canForward = false;
  bool txRxFlag = false;
  float reservationDuration = 0.0f;
  float repeatInterval = 0.0f;
  FJAGE_CHILD_MESSAGE(RxJanusFrameNtf, RxFrameNtf, "org.arl.unet.phy.RxJanusFrameNtf", fjage::Performative::INFORM, classUserID, appType, appData, mobility, canForward, txRxFlag, reservationDuration, repeatInterval)
};

namespace detail {
struct RxSWiG1FrameNtfDefaults : RxFrameNtf {
  RxSWiG1FrameNtfDefaults() {
    type = 3;
  }
};
} // namespace detail

struct RxSWiG1FrameNtf : detail::RxSWiG1FrameNtfDefaults {
  int64_t appData = 0;
  FJAGE_CHILD_MESSAGE(RxSWiG1FrameNtf, RxFrameNtf, "org.arl.unet.phy.RxSWiG1FrameNtf", fjage::Performative::INFORM, appData)
};

struct RemoteMessageNtf : DatagramNtf {
  std::string mimeType = "application/octet-stream";
  FJAGE_CHILD_MESSAGE(RemoteMessageNtf, DatagramNtf, "org.arl.unet.remote.RemoteMessageNtf", fjage::Performative::INFORM, mimeType)
};

namespace detail {
struct RemoteTextNtfDefaults : RemoteMessageNtf {
  RemoteTextNtfDefaults() {
    mimeType = "application/x-chat";
  }
};
} // namespace detail

struct RemoteTextNtf : detail::RemoteTextNtfDefaults {
  std::optional<std::string> text;
  FJAGE_CHILD_MESSAGE(RemoteTextNtf, RemoteMessageNtf, "org.arl.unet.remote.RemoteTextNtf", fjage::Performative::INFORM, text)
};

struct DatagramReq : fjage::Message {
  std::optional<std::vector<uint8_t>> data;
  int32_t to = 0;
  int32_t from = 0;
  int32_t protocol = 0;
  std::optional<bool> reliability;
  Robustness robustness = Robustness::NORMAL;
  float ttl = std::numeric_limits<float>::quiet_NaN();
  Priority priority = Priority::NORMAL;
  bool shortcircuit = true;
  std::optional<std::string> route;
  bool progress = false;
  FJAGE_MESSAGE(DatagramReq, "org.arl.unet.DatagramReq", fjage::Performative::REQUEST, data, to, from, protocol, reliability, robustness, ttl, priority, shortcircuit, route, progress)
};

struct DatagramTraceReq : DatagramReq {
  FJAGE_CHILD_MESSAGE(DatagramTraceReq, DatagramReq, "org.arl.unet.net.DatagramTraceReq", fjage::Performative::REQUEST)
};

struct TxFrameReq : DatagramReq {
  int32_t type = 1;
  bool timestamped = false;
  std::optional<int64_t> txStartTime;
  bool wakeup = false;
  FJAGE_CHILD_MESSAGE(TxFrameReq, DatagramReq, "org.arl.unet.phy.TxFrameReq", fjage::Performative::REQUEST, type, timestamped, txStartTime, wakeup)
};

namespace detail {
struct TxJanusFrameReqDefaults : TxFrameReq {
  TxJanusFrameReqDefaults() {
    type = 3;
  }
};
} // namespace detail

struct TxJanusFrameReq : detail::TxJanusFrameReqDefaults {
  int32_t classUserID = 42;
  int32_t appType = 0;
  int64_t appData = 0;
  std::optional<bool> mobility;
  std::optional<bool> canForward;
  bool txRxFlag = true;
  float reservationDuration = 0.0f;
  float repeatInterval = 0.0f;
  FJAGE_CHILD_MESSAGE(TxJanusFrameReq, TxFrameReq, "org.arl.unet.phy.TxJanusFrameReq", fjage::Performative::REQUEST, classUserID, appType, appData, mobility, canForward, txRxFlag, reservationDuration, repeatInterval)
};

namespace detail {
struct TxSWiG1FrameReqDefaults : TxFrameReq {
  TxSWiG1FrameReqDefaults() {
    type = 3;
  }
};
} // namespace detail

struct TxSWiG1FrameReq : detail::TxSWiG1FrameReqDefaults {
  int64_t appData = 0;
  FJAGE_CHILD_MESSAGE(TxSWiG1FrameReq, TxFrameReq, "org.arl.unet.phy.TxSWiG1FrameReq", fjage::Performative::REQUEST, appData)
};

struct RemoteMessageReq : DatagramReq {
  std::string mimeType = "application/octet-stream";
  std::optional<std::string> remoteRecipient;
  std::optional<std::string> mailbox;
  std::optional<std::string> messageClass;
  FJAGE_CHILD_MESSAGE(RemoteMessageReq, DatagramReq, "org.arl.unet.remote.RemoteMessageReq", fjage::Performative::REQUEST, mimeType, remoteRecipient, mailbox, messageClass)
};

namespace detail {
struct RemoteExecReqDefaults : RemoteMessageReq {
  RemoteExecReqDefaults() {
    mimeType = "application/x-command";
  }
};
} // namespace detail

struct RemoteExecReq : detail::RemoteExecReqDefaults {
  std::optional<std::string> command;
  std::optional<std::string> credentials;
  FJAGE_CHILD_MESSAGE(RemoteExecReq, RemoteMessageReq, "org.arl.unet.remote.RemoteExecReq", fjage::Performative::REQUEST, command, credentials)
};

namespace detail {
struct RemoteTextReqDefaults : RemoteMessageReq {
  RemoteTextReqDefaults() {
    mimeType = "application/x-chat";
  }
};
} // namespace detail

struct RemoteTextReq : detail::RemoteTextReqDefaults {
  std::optional<std::string> text;
  FJAGE_CHILD_MESSAGE(RemoteTextReq, RemoteMessageReq, "org.arl.unet.remote.RemoteTextReq", fjage::Performative::REQUEST, text)
};

struct DatagramTransmissionNtf : fjage::Message {
  int32_t to = -1;
  FJAGE_MESSAGE(DatagramTransmissionNtf, "org.arl.unet.DatagramTransmissionNtf", fjage::Performative::INFORM, to)
};

struct TxFrameNtf : DatagramTransmissionNtf {
  std::optional<int64_t> txStartTime;
  int32_t type = -1;
  std::optional<std::vector<double>> location;
  FJAGE_CHILD_MESSAGE(TxFrameNtf, DatagramTransmissionNtf, "org.arl.unet.phy.TxFrameNtf", fjage::Performative::INFORM, txStartTime, type, location)
};

struct FailureNtf : fjage::Message {
  std::optional<std::string> reason;
  FJAGE_MESSAGE(FailureNtf, "org.arl.unet.FailureNtf", fjage::Performative::FAILURE, reason)
};

struct ParamChangeNtf : fjage::Message {
  fjage::Map paramValues;
  std::vector<std::string> readonly;
  int32_t index = -1;
  FJAGE_MESSAGE(ParamChangeNtf, "org.arl.unet.ParamChangeNtf", fjage::Performative::INFORM, paramValues, readonly, index)
};

struct ProgressNtf : fjage::Message {
  int32_t peer = 0;
  int64_t transferred = 0;
  int64_t total = 0;
  bool incoming = false;
  std::optional<std::string> filename;
  FJAGE_MESSAGE(ProgressNtf, "org.arl.unet.ProgressNtf", fjage::Performative::INFORM, peer, transferred, total, incoming, filename)
};

struct RefuseRsp : fjage::Message {
  std::optional<std::string> reason;
  FJAGE_MESSAGE(RefuseRsp, "org.arl.unet.RefuseRsp", fjage::Performative::REFUSE, reason)
};

struct SystemNtf : fjage::Message {
  // details is not a member: its value can be of any type, and is read by name from a fjage::GenericMessage
  std::string level = "WARNING";
  std::optional<std::string> description;
  FJAGE_MESSAGE(SystemNtf, "org.arl.unet.SystemNtf", fjage::Performative::INFORM, level, description)
};

struct TestReportNtf : fjage::Message {
  std::optional<std::vector<std::string>> report;
  bool pass = true;
  FJAGE_MESSAGE(TestReportNtf, "org.arl.unet.TestReportNtf", fjage::Performative::INFORM, report, pass)
};

struct AddressAllocReq : fjage::Message {
  std::optional<std::string> name;
  std::optional<int32_t> addressSize;
  FJAGE_MESSAGE(AddressAllocReq, "org.arl.unet.addr.AddressAllocReq", fjage::Performative::REQUEST, name, addressSize)
};

struct AddressAllocRsp : fjage::Message {
  int32_t address = -1;
  FJAGE_MESSAGE(AddressAllocRsp, "org.arl.unet.addr.AddressAllocRsp", fjage::Performative::INFORM, address)
};

struct AddressResolutionReq : fjage::Message {
  std::optional<std::string> name;
  FJAGE_MESSAGE(AddressResolutionReq, "org.arl.unet.addr.AddressResolutionReq", fjage::Performative::REQUEST, name)
};

struct AddressResolutionRsp : fjage::Message {
  int32_t address = -1;
  std::optional<std::string> name;
  FJAGE_MESSAGE(AddressResolutionRsp, "org.arl.unet.addr.AddressResolutionRsp", fjage::Performative::INFORM, address, name)
};

struct BasebandSignal : fjage::Message {
  std::optional<fjage::FloatArray> signal;
  float fc = -1.0f;
  float fs = -1.0f;
  int32_t channels = 1;
  int32_t preamble = 0;
  FJAGE_MESSAGE(BasebandSignal, "org.arl.unet.bb.BasebandSignal", fjage::Performative::INFORM, signal, fc, fs, channels, preamble)
};

struct RxBasebandSignalNtf : BasebandSignal {
  std::optional<int64_t> rxStartTime;
  std::optional<std::vector<double>> location;
  float rssi = std::numeric_limits<float>::quiet_NaN();
  int32_t preambleLength = 0;
  FJAGE_CHILD_MESSAGE(RxBasebandSignalNtf, BasebandSignal, "org.arl.unet.bb.RxBasebandSignalNtf", fjage::Performative::INFORM, rxStartTime, location, rssi, preambleLength)
};

struct TxBasebandSignalReq : BasebandSignal {
  std::optional<int64_t> txStartTime;
  bool wakeup = false;
  std::optional<float> powerLevel;
  FJAGE_CHILD_MESSAGE(TxBasebandSignalReq, BasebandSignal, "org.arl.unet.bb.TxBasebandSignalReq", fjage::Performative::REQUEST, txStartTime, wakeup, powerLevel)
};

struct SignalToFrameReq : BasebandSignal {
  std::optional<int64_t> rxStartTime;
  std::optional<std::vector<double>> location;
  float rssi = std::numeric_limits<float>::quiet_NaN();
  int32_t preambleLength = 0;
  FJAGE_CHILD_MESSAGE(SignalToFrameReq, BasebandSignal, "org.arl.unet.phy.SignalToFrameReq", fjage::Performative::REQUEST, rxStartTime, location, rssi, preambleLength)
};

struct DetectionNtf : fjage::Message {
  std::optional<int64_t> captureStartTime;
  std::optional<int64_t> rxStartTime;
  std::optional<int32_t> rxDuration;
  int32_t preamble = -1;
  float detector = 0.0f;
  FJAGE_MESSAGE(DetectionNtf, "org.arl.unet.bb.DetectionNtf", fjage::Performative::INFORM, captureStartTime, rxStartTime, rxDuration, preamble, detector)
};

struct GetPreambleSignalReq : fjage::Message {
  int32_t preamble = -1;
  FJAGE_MESSAGE(GetPreambleSignalReq, "org.arl.unet.bb.GetPreambleSignalReq", fjage::Performative::REQUEST, preamble)
};

struct RecordBasebandSignalReq : fjage::Message {
  std::optional<int64_t> recStartTime;
  std::optional<int32_t> recLength;
  FJAGE_MESSAGE(RecordBasebandSignalReq, "org.arl.unet.bb.RecordBasebandSignalReq", fjage::Performative::REQUEST, recStartTime, recLength)
};

struct TxEndNtf : fjage::Message {
  std::optional<int64_t> txStartTime;
  int32_t preamble = -1;
  std::optional<std::vector<double>> location;
  FJAGE_MESSAGE(TxEndNtf, "org.arl.unet.bb.TxEndNtf", fjage::Performative::INFORM, txStartTime, preamble, location)
};

struct TxStartNtf : fjage::Message {
  std::optional<int64_t> txStartTime;
  std::optional<int32_t> txDuration;
  int32_t preamble = -1;
  FJAGE_MESSAGE(TxStartNtf, "org.arl.unet.bb.TxStartNtf", fjage::Performative::INFORM, txStartTime, txDuration, preamble)
};

struct PMMSleepReq : fjage::Message {
  bool wakeOnAcoustic = false;
  bool wakeOnGPIO = false;
  FJAGE_MESSAGE(PMMSleepReq, "org.arl.unet.device.PMMSleepReq", fjage::Performative::REQUEST, wakeOnAcoustic, wakeOnGPIO)
};

struct LinkActivityNtf : fjage::Message {
  int32_t peer = -1;
  std::optional<LinkActivity> activity;
  float duration = 0.0f;
  FJAGE_MESSAGE(LinkActivityNtf, "org.arl.unet.link.LinkActivityNtf", fjage::Performative::INFORM, peer, activity, duration)
};

struct LinkPerformanceNtf : fjage::Message {
  int32_t to = 0;
  std::optional<std::string> schemeCode;
  std::optional<int32_t> powerLevel;
  int32_t bits = 0;
  std::optional<std::vector<int32_t>> errors;
  std::optional<std::vector<float>> rssi;
  FJAGE_MESSAGE(LinkPerformanceNtf, "org.arl.unet.link.LinkPerformanceNtf", fjage::Performative::INFORM, to, schemeCode, powerLevel, bits, errors, rssi)
};

struct LinkSchemeNtf : fjage::Message {
  int32_t to = 0;
  std::optional<std::string> schemeCode;
  std::optional<int32_t> powerLevel;
  int32_t type = 2;
  FJAGE_MESSAGE(LinkSchemeNtf, "org.arl.unet.link.LinkSchemeNtf", fjage::Performative::INFORM, to, schemeCode, powerLevel, type)
};

struct LinkSchemeReq : fjage::Message {
  int32_t to = -1;
  std::optional<std::string> schemeCode;
  std::optional<int32_t> powerLevel;
  int32_t test = 0;
  bool rxOnly = false;
  FJAGE_MESSAGE(LinkSchemeReq, "org.arl.unet.link.LinkSchemeReq", fjage::Performative::REQUEST, to, schemeCode, powerLevel, test, rxOnly)
};

struct LinkStatusNtf : fjage::Message {
  int32_t to = 0;
  std::optional<bool> up;
  std::optional<float> quality;
  FJAGE_MESSAGE(LinkStatusNtf, "org.arl.unet.link.LinkStatusNtf", fjage::Performative::INFORM, to, up, quality)
};

struct LinkTuneReq : fjage::Message {
  int32_t to = -1;
  bool inbound = false;
  int32_t candidates = 3;
  int32_t frames = 0;
  FJAGE_MESSAGE(LinkTuneReq, "org.arl.unet.link.LinkTuneReq", fjage::Performative::REQUEST, to, inbound, candidates, frames)
};

struct PredictPerformanceNtf : fjage::Message {
  int32_t to = 0;
  std::optional<std::string> schemeCode;
  double ber = std::numeric_limits<double>::quiet_NaN();
  double berSigma = std::numeric_limits<double>::quiet_NaN();
  bool valid = false;
  double age = std::numeric_limits<double>::quiet_NaN();
  std::optional<std::string> fec;
  bool fecOk = false;
  FJAGE_MESSAGE(PredictPerformanceNtf, "org.arl.unet.link.PredictPerformanceNtf", fjage::Performative::INFORM, to, schemeCode, ber, berSigma, valid, age, fec, fecOk)
};

struct PredictPerformanceReq : fjage::Message {
  int32_t to = -1;
  std::optional<std::string> schemeCode;
  FJAGE_MESSAGE(PredictPerformanceReq, "org.arl.unet.link.PredictPerformanceReq", fjage::Performative::REQUEST, to, schemeCode)
};

struct ProbeReq : fjage::Message {
  int32_t to = -1;
  int32_t delay = 0;
  std::optional<int32_t> powerLevel;
  FJAGE_MESSAGE(ProbeReq, "org.arl.unet.link.ProbeReq", fjage::Performative::REQUEST, to, delay, powerLevel)
};

struct BeaconReq : fjage::Message {
  int32_t type = 0;
  int32_t to = 0;
  bool txLocation = false;
  std::optional<std::vector<uint8_t>> data;
  FJAGE_MESSAGE(BeaconReq, "org.arl.unet.localization.BeaconReq", fjage::Performative::REQUEST, type, to, txLocation, data)
};

struct BearingNtf : fjage::Message {
  std::optional<double> azimuth;
  std::optional<double> elevation;
  std::optional<double> worldAzimuth;
  std::optional<double> worldElevation;
  std::optional<int64_t> rxStartTime;
  std::optional<double> pitch;
  std::optional<double> roll;
  std::optional<double> yaw;
  std::optional<std::vector<double>> location;
  FJAGE_MESSAGE(BearingNtf, "org.arl.unet.localization.BearingNtf", fjage::Performative::INFORM, azimuth, elevation, worldAzimuth, worldElevation, rxStartTime, pitch, roll, yaw, location)
};

struct InterrogationNtf : fjage::Message {
  int32_t from = 0;
  int32_t to = 0;
  int32_t type = 0;
  int64_t rxStartTime = 0;
  std::optional<std::vector<uint8_t>> data;
  bool responded = false;
  FJAGE_MESSAGE(InterrogationNtf, "org.arl.unet.localization.InterrogationNtf", fjage::Performative::INFORM, from, to, type, rxStartTime, data, responded)
};

struct PeerLocationNtf : fjage::Message {
  int32_t peer = -1;
  std::optional<std::vector<double>> peerLocation;
  std::optional<int64_t> rxStartTime;
  std::optional<std::vector<double>> location;
  FJAGE_MESSAGE(PeerLocationNtf, "org.arl.unet.localization.PeerLocationNtf", fjage::Performative::INFORM, peer, FJAGE_LIST(peerLocation), rxStartTime, FJAGE_LIST(location))
};

struct RangeNtf : fjage::Message {
  int32_t from = 0;
  int32_t to = 0;
  std::optional<int64_t> rxStartTime;
  std::optional<float> range;
  std::optional<int64_t> offset;
  std::optional<std::vector<double>> location;
  std::optional<std::vector<double>> peerLocation;
  std::optional<std::vector<uint8_t>> data;
  FJAGE_MESSAGE(RangeNtf, "org.arl.unet.localization.RangeNtf", fjage::Performative::INFORM, from, to, rxStartTime, range, offset, location, peerLocation, data)
};

struct RangeReq : fjage::Message {
  int32_t to = -1;
  bool requestLocation = false;
  std::optional<std::vector<uint8_t>> data;
  FJAGE_MESSAGE(RangeReq, "org.arl.unet.localization.RangeReq", fjage::Performative::REQUEST, to, requestLocation, data)
};

struct RespondReq : fjage::Message {
  int32_t to = 0;
  int32_t type = 0;
  int64_t rxStartTime = 0;
  std::optional<std::vector<uint8_t>> data;
  FJAGE_MESSAGE(RespondReq, "org.arl.unet.localization.RespondReq", fjage::Performative::REQUEST, to, type, rxStartTime, data)
};

struct ReservationAcceptReq : fjage::Message {
  std::optional<std::string> id;
  std::optional<std::vector<uint8_t>> payload;
  FJAGE_MESSAGE(ReservationAcceptReq, "org.arl.unet.mac.ReservationAcceptReq", fjage::Performative::REQUEST, id, payload)
};

struct ReservationCancelReq : fjage::Message {
  std::optional<std::string> id;
  FJAGE_MESSAGE(ReservationCancelReq, "org.arl.unet.mac.ReservationCancelReq", fjage::Performative::REQUEST, id)
};

struct ReservationNtf : fjage::Message {
  std::optional<std::string> id;
  float duration = 0.0f;
  std::optional<int64_t> startTime;
  FJAGE_MESSAGE(ReservationNtf, "org.arl.unet.mac.ReservationNtf", fjage::Performative::INFORM, id, duration, startTime)
};

struct ReservationReq : fjage::Message {
  int32_t to = 0;
  float duration = 0.0f;
  std::optional<std::vector<uint8_t>> payload;
  bool reliable = false;
  std::optional<float> ttl;
  Priority priority = Priority::NORMAL;
  std::optional<int64_t> startTime;
  FJAGE_MESSAGE(ReservationReq, "org.arl.unet.mac.ReservationReq", fjage::Performative::REQUEST, to, duration, payload, reliable, ttl, priority, startTime)
};

struct ReservationRsp : fjage::Message {
  std::optional<int64_t> estimatedStartTime;
  FJAGE_MESSAGE(ReservationRsp, "org.arl.unet.mac.ReservationRsp", fjage::Performative::AGREE, estimatedStartTime)
};

struct ReservationStatusNtf : fjage::Message {
  int32_t to = 0;
  int32_t from = -1;
  std::optional<ReservationStatus> status;
  std::optional<std::vector<uint8_t>> payload;
  FJAGE_MESSAGE(ReservationStatusNtf, "org.arl.unet.mac.ReservationStatusNtf", fjage::Performative::INFORM, to, from, status, payload)
};

struct TxAckReq : fjage::Message {
  std::optional<std::string> requestID;
  std::optional<std::vector<uint8_t>> payload;
  FJAGE_MESSAGE(TxAckReq, "org.arl.unet.mac.TxAckReq", fjage::Performative::REQUEST, requestID, payload)
};

struct GetRouteReq : fjage::Message {
  int32_t to = -1;
  std::optional<std::string> uuid;
  bool all = false;
  FJAGE_MESSAGE(GetRouteReq, "org.arl.unet.net.GetRouteReq", fjage::Performative::REQUEST, to, uuid, all)
};

struct RouteDiscoveryNtf : fjage::Message {
  int32_t to = 0;
  int32_t nextHop = -1;
  std::optional<fjage::AgentID> link;
  bool reliability = true;
  int32_t hops = 0;
  std::optional<std::vector<int32_t>> route;
  FJAGE_MESSAGE(RouteDiscoveryNtf, "org.arl.unet.net.RouteDiscoveryNtf", fjage::Performative::INFORM, to, nextHop, link, reliability, hops, FJAGE_LIST(route))
};

struct RouteDiscoveryReq : fjage::Message {
  int32_t to = -1;
  int32_t maxHops = 3;
  int32_t count = 3;
  float interval = 20.0f;
  FJAGE_MESSAGE(RouteDiscoveryReq, "org.arl.unet.net.RouteDiscoveryReq", fjage::Performative::REQUEST, to, maxHops, count, interval)
};

struct RouteInfo : fjage::Message {
  std::optional<RouteInfoOperation> op;
  std::optional<std::string> uuid;
  std::optional<int32_t> to;
  std::optional<int32_t> nextHop;
  std::optional<fjage::AgentID> link;
  std::optional<bool> reliability;
  std::optional<int32_t> hops;
  std::optional<float> dataRate;
  std::optional<int32_t> MTU;
  std::optional<int32_t> RTU;
  std::optional<float> metric;
  std::optional<bool> enabled;
  std::optional<bool> auto_;
  std::optional<float> poll;
  FJAGE_MESSAGE(RouteInfo, "org.arl.unet.net.RouteInfo", fjage::Performative::INFORM, op, uuid, to, nextHop, link, reliability, hops, dataRate, MTU, RTU, metric, enabled, FJAGE_NAMED(auto_, "auto"), poll)
};

struct EditRouteReq : RouteInfo {
  FJAGE_CHILD_MESSAGE(EditRouteReq, RouteInfo, "org.arl.unet.net.EditRouteReq", fjage::Performative::REQUEST)
};

struct RouteChangeNtf : RouteInfo {
  FJAGE_CHILD_MESSAGE(RouteChangeNtf, RouteInfo, "org.arl.unet.net.RouteChangeNtf", fjage::Performative::INFORM)
};

struct RouteRsp : RouteInfo {
  FJAGE_CHILD_MESSAGE(RouteRsp, RouteInfo, "org.arl.unet.net.RouteRsp", fjage::Performative::INFORM)
};

struct RouteTraceNtf : fjage::Message {
  int32_t to = -1;
  std::optional<std::vector<int32_t>> trace;
  FJAGE_MESSAGE(RouteTraceNtf, "org.arl.unet.net.RouteTraceNtf", fjage::Performative::INFORM, to, FJAGE_LIST(trace))
};

struct RouteTraceReq : fjage::Message {
  int32_t to = -1;
  FJAGE_MESSAGE(RouteTraceReq, "org.arl.unet.net.RouteTraceReq", fjage::Performative::REQUEST, to)
};

struct BadFrameNtf : fjage::Message {
  std::optional<int64_t> rxStartTime;
  std::optional<std::vector<double>> location;
  std::optional<std::vector<uint8_t>> bytes;
  std::optional<std::vector<float>> metrics;
  int32_t type = -1;
  float rssi = std::numeric_limits<float>::quiet_NaN();
  std::optional<std::string> schemeCode;
  FJAGE_MESSAGE(BadFrameNtf, "org.arl.unet.phy.BadFrameNtf", fjage::Performative::INFORM, rxStartTime, location, bytes, metrics, type, rssi, schemeCode)
};

struct FecDecodeReq : fjage::Message {
  int32_t type = 2;
  std::optional<int64_t> rxStartTime;
  std::optional<std::vector<double>> location;
  float rssi = std::numeric_limits<float>::quiet_NaN();
  std::optional<std::vector<float>> metrics;
  FJAGE_MESSAGE(FecDecodeReq, "org.arl.unet.phy.FecDecodeReq", fjage::Performative::REQUEST, type, rxStartTime, location, rssi, metrics)
};

struct FrameToSignalReq : fjage::Message {
  std::optional<std::vector<uint8_t>> data;
  std::optional<std::vector<uint8_t>> bytes;
  int32_t to = 0;
  int32_t from = 0;
  int32_t protocol = 0;
  int32_t type = 1;
  FJAGE_MESSAGE(FrameToSignalReq, "org.arl.unet.phy.FrameToSignalReq", fjage::Performative::REQUEST, data, bytes, to, from, protocol, type)
};

struct RxFrameStartNtf : fjage::Message {
  std::optional<int64_t> rxStartTime;
  std::optional<int32_t> rxDuration;
  int32_t type = -1;
  float detector = 0.0f;
  FJAGE_MESSAGE(RxFrameStartNtf, "org.arl.unet.phy.RxFrameStartNtf", fjage::Performative::INFORM, rxStartTime, rxDuration, type, detector)
};

struct TxFrameStartNtf : fjage::Message {
  std::optional<int64_t> txStartTime;
  std::optional<int32_t> txDuration;
  int32_t type = -1;
  int32_t to = -1;
  FJAGE_MESSAGE(TxFrameStartNtf, "org.arl.unet.phy.TxFrameStartNtf", fjage::Performative::INFORM, txStartTime, txDuration, type, to)
};

struct RemoteFileGetReq : fjage::Message {
  int32_t to = -1;
  std::optional<std::string> filename;
  std::optional<std::string> localFilename;
  std::optional<std::string> credentials;
  bool progress = false;
  bool resume = true;
  Priority priority = Priority::NORMAL;
  FJAGE_MESSAGE(RemoteFileGetReq, "org.arl.unet.remote.RemoteFileGetReq", fjage::Performative::REQUEST, to, filename, localFilename, credentials, progress, resume, priority)
};

struct RemoteFileNtf : fjage::Message {
  int32_t from = -1;
  std::optional<std::vector<uint8_t>> data;
  std::optional<std::string> filename;
  float transferDuration = std::numeric_limits<float>::quiet_NaN();
  FJAGE_MESSAGE(RemoteFileNtf, "org.arl.unet.remote.RemoteFileNtf", fjage::Performative::INFORM, from, data, filename, transferDuration)
};

struct RemoteFilePutReq : fjage::Message {
  int32_t to = -1;
  std::optional<std::vector<uint8_t>> data;
  std::optional<std::string> filename;
  std::optional<std::string> localFilename;
  bool resume = true;
  bool progress = false;
  std::optional<std::string> credentials;
  Priority priority = Priority::NORMAL;
  FJAGE_MESSAGE(RemoteFilePutReq, "org.arl.unet.remote.RemoteFilePutReq", fjage::Performative::REQUEST, to, data, filename, localFilename, resume, progress, credentials, priority)
};

struct AboutToSleepNtf : fjage::Message {
  int64_t scheduledNextWakeupTime = 0;
  FJAGE_MESSAGE(AboutToSleepNtf, "org.arl.unet.scheduler.AboutToSleepNtf", fjage::Performative::INFORM, scheduledNextWakeupTime)
};

struct AddScheduledTaskReq : fjage::Message {
  std::optional<std::string> scheduler;
  std::string minute = "*";
  std::string hour = "*";
  std::string date = "*";
  std::string month = "*";
  std::string year = "*";
  std::string day = "*";
  std::optional<std::string> cmd;
  std::optional<std::string> shell;
  bool persist = true;
  bool repeat = true;
  FJAGE_MESSAGE(AddScheduledTaskReq, "org.arl.unet.scheduler.AddScheduledTaskReq", fjage::Performative::REQUEST, scheduler, minute, hour, date, month, year, day, cmd, shell, persist, repeat)
};

struct GetScheduleReq : fjage::Message {
  FJAGE_MESSAGE(GetScheduleReq, "org.arl.unet.scheduler.GetScheduleReq", fjage::Performative::REQUEST)
};

struct RemoveScheduledTaskReq : fjage::Message {
  std::optional<std::string> id;
  FJAGE_MESSAGE(RemoveScheduledTaskReq, "org.arl.unet.scheduler.RemoveScheduledTaskReq", fjage::Performative::REQUEST, id)
};

struct ScheduledTaskRsp : fjage::Message {
  // tasks is not a member: a list of values of any type cannot be read in C++ yet
  FJAGE_MESSAGE(ScheduledTaskRsp, "org.arl.unet.scheduler.ScheduledTaskRsp", fjage::Performative::INFORM)
};

struct SleepReq : fjage::Message {
  FJAGE_MESSAGE(SleepReq, "org.arl.unet.scheduler.SleepReq", fjage::Performative::REQUEST)
};

struct StayAwakeReq : fjage::Message {
  int32_t seconds = 0;
  FJAGE_MESSAGE(StayAwakeReq, "org.arl.unet.scheduler.StayAwakeReq", fjage::Performative::REQUEST, seconds)
};

struct WakeFromSleepNtf : fjage::Message {
  FJAGE_MESSAGE(WakeFromSleepNtf, "org.arl.unet.scheduler.WakeFromSleepNtf", fjage::Performative::INFORM)
};

struct SpeedTestReq : fjage::Message {
  int32_t to = -1;
  int32_t count = 0;
  FJAGE_MESSAGE(SpeedTestReq, "org.arl.unet.utils.SpeedTestReq", fjage::Performative::REQUEST, to, count)
};

} // namespace unetsocket

#endif /* UNETSOCKET_MESSAGES_HPP */
