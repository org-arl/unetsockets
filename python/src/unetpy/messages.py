"""Pre-defined message classes for UnetStack communication.

This module defines a class for each standard UnetStack message. Each class
is registered with fjagepy under its Java class name, so incoming messages
are inflated into these classes, and fields can be given as keyword arguments
(for example `DatagramReq(to=31, data=[1, 2, 3])`).

Messages follow the UnetStack inheritance hierarchy. For example,
`RxFrameNtf` extends `DatagramNtf`, so `isinstance(rx, DatagramNtf)`
returns `True` for `RxFrameNtf` instances.
"""

from __future__ import annotations

from fjagepy import Message, message

# unet
@message("org.arl.unet.TestReportNtf")
class TestReportNtf(Message): ...

@message("org.arl.unet.AbnormalTerminationNtf")
class AbnormalTerminationNtf(Message): ...

@message("org.arl.unet.CapabilityListRsp")
class CapabilityListRsp(Message): ...

@message("org.arl.unet.CapabilityReq")
class CapabilityReq(Message): ...

@message("org.arl.unet.ClearReq")
class ClearReq(Message): ...

@message("org.arl.unet.DatagramCancelReq")
class DatagramCancelReq(Message): ...

@message("org.arl.unet.DatagramDeliveryNtf")
class DatagramDeliveryNtf(Message): ...

@message("org.arl.unet.DatagramFailureNtf")
class DatagramFailureNtf(Message): ...

@message("org.arl.unet.DatagramNtf")
class DatagramNtf(Message): ...

@message("org.arl.unet.DatagramProgressNtf")
class DatagramProgressNtf(Message): ...

@message("org.arl.unet.DatagramReq")
class DatagramReq(Message): ...

@message("org.arl.unet.ParamChangeNtf")
class ParamChangeNtf(Message): ...

@message("org.arl.unet.RefuseRsp")
class RefuseRsp(Message): ...

@message("org.arl.unet.FailureNtf")
class FailureNtf(Message): ...

@message("org.arl.unet.DatagramTransmissionNtf")
class DatagramTransmissionNtf(Message): ...

# net
@message("org.arl.unet.net.DatagramTraceReq")
class DatagramTraceReq(Message): ...

@message("org.arl.unet.net.RouteDiscoveryReq")
class RouteDiscoveryReq(Message): ...

@message("org.arl.unet.net.RouteTraceReq")
class RouteTraceReq(Message): ...

@message("org.arl.unet.net.RouteDiscoveryNtf")
class RouteDiscoveryNtf(Message): ...

@message("org.arl.unet.net.RouteTraceNtf")
class RouteTraceNtf(Message): ...


# phy
@message("org.arl.unet.phy.FecDecodeReq")
class FecDecodeReq(Message): ...

@message("org.arl.unet.phy.RxJanusFrameNtf")
class RxJanusFrameNtf(Message): ...

@message("org.arl.unet.phy.TxJanusFrameReq")
class TxJanusFrameReq(Message): ...

@message("org.arl.unet.phy.BadFrameNtf")
class BadFrameNtf(Message): ...

@message("org.arl.unet.phy.BadRangeNtf")
class BadRangeNtf(Message): ...

@message("org.arl.unet.phy.BeaconReq")
class BeaconReq(Message): ...

@message("org.arl.unet.phy.ClearSyncReq")
class ClearSyncReq(Message): ...

@message("org.arl.unet.phy.CollisionNtf")
class CollisionNtf(Message): ...

@message("org.arl.unet.phy.RxFrameNtf")
class RxFrameNtf(DatagramNtf): ...

@message("org.arl.unet.phy.RxFrameStartNtf")
class RxFrameStartNtf(Message): ...

@message("org.arl.unet.phy.SyncInfoReq")
class SyncInfoReq(Message): ...

@message("org.arl.unet.phy.SyncInfoRsp")
class SyncInfoRsp(Message): ...

@message("org.arl.unet.phy.TxFrameNtf")
class TxFrameNtf(DatagramTransmissionNtf): ...

@message("org.arl.unet.phy.TxFrameReq")
class TxFrameReq(DatagramReq): ...

@message("org.arl.unet.phy.TxFrameStartNtf")
class TxFrameStartNtf(Message): ...

@message("org.arl.unet.phy.TxRawFrameReq")
class TxRawFrameReq(Message): ...


# addr
@message("org.arl.unet.addr.AddressAllocReq")
class AddressAllocReq(Message): ...

@message("org.arl.unet.addr.AddressAllocRsp")
class AddressAllocRsp(Message): ...

@message("org.arl.unet.addr.AddressResolutionReq")
class AddressResolutionReq(Message): ...

@message("org.arl.unet.addr.AddressResolutionRsp")
class AddressResolutionRsp(Message): ...


# bb
@message("org.arl.unet.bb.BasebandSignal")
class BasebandSignal(Message): ...

@message("org.arl.unet.bb.RecordBasebandSignalReq")
class RecordBasebandSignalReq(Message): ...

@message("org.arl.unet.bb.RxBasebandSignalNtf")
class RxBasebandSignalNtf(BasebandSignal): ...

@message("org.arl.unet.bb.TxBasebandSignalReq")
class TxBasebandSignalReq(BasebandSignal): ...


# link
@message("org.arl.unet.link.LinkStatusNtf")
class LinkStatusNtf(Message): ...


# localization
@message("org.arl.unet.localization.RangeNtf")
class RangeNtf(Message): ...

@message("org.arl.unet.localization.RangeReq")
class RangeReq(Message): ...

@message("org.arl.unet.localization.RespondReq")
class RespondReq(Message): ...

@message("org.arl.unet.localization.InterrogationNtf")
class InterrogationNtf(Message): ...


# mac
@message("org.arl.unet.mac.ReservationAcceptReq")
class ReservationAcceptReq(Message): ...

@message("org.arl.unet.mac.ReservationCancelReq")
class ReservationCancelReq(Message): ...

@message("org.arl.unet.mac.ReservationReq")
class ReservationReq(Message): ...

@message("org.arl.unet.mac.ReservationRsp")
class ReservationRsp(Message): ...

@message("org.arl.unet.mac.ReservationStatusNtf")
class ReservationStatusNtf(Message): ...

@message("org.arl.unet.mac.RxAckNtf")
class RxAckNtf(Message): ...

@message("org.arl.unet.mac.TxAckReq")
class TxAckReq(Message): ...


# remote
@message("org.arl.unet.remote.RemoteFileGetReq")
class RemoteFileGetReq(Message): ...

@message("org.arl.unet.remote.RemoteFileNtf")
class RemoteFileNtf(Message): ...

@message("org.arl.unet.remote.RemoteFilePutReq")
class RemoteFilePutReq(Message): ...

@message("org.arl.unet.remote.RemoteFailureNtf")
class RemoteFailureNtf(DatagramFailureNtf): ...

@message("org.arl.unet.remote.RemoteSuccessNtf")
class RemoteSuccessNtf(DatagramDeliveryNtf): ...

@message("org.arl.unet.remote.RemoteMessageReq")
class RemoteMessageReq(DatagramReq): ...

@message("org.arl.unet.remote.RemoteMessageNtf")
class RemoteMessageNtf(DatagramNtf): ...

@message("org.arl.unet.remote.RemoteTextNtf")
class RemoteTextNtf(RemoteMessageNtf): ...

@message("org.arl.unet.remote.RemoteTextReq")
class RemoteTextReq(RemoteMessageReq): ...

@message("org.arl.unet.remote.RemoteExecReq")
class RemoteExecReq(RemoteMessageReq): ...


# scheduler
@message("org.arl.unet.scheduler.AddScheduledSleepReq")
class AddScheduledSleepReq(Message): ...

@message("org.arl.unet.scheduler.GetSleepScheduleReq")
class GetSleepScheduleReq(Message): ...

@message("org.arl.unet.scheduler.RemoveScheduledSleepReq")
class RemoveScheduledSleepReq(Message): ...

@message("org.arl.unet.scheduler.SleepScheduleRsp")
class SleepScheduleRsp(Message): ...

@message("org.arl.unet.scheduler.WakeFromSleepNtf")
class WakeFromSleepNtf(Message): ...


# state
@message("org.arl.unet.state.ClearStateReq")
class ClearStateReq(Message): ...

@message("org.arl.unet.state.SaveStateReq")
class SaveStateReq(Message): ...



# Build __all__ dynamically from module globals (message classes only)
# Message class names follow naming conventions: end with Req, Rsp, Ntf, or are BasebandSignal
_MESSAGE_SUFFIXES = ("Req", "Rsp", "Ntf")
_MESSAGE_SPECIAL = ("BasebandSignal",)

__all__ = [
    name for name, obj in list(globals().items())
    if not name.startswith("_")
    and isinstance(obj, type)
    and (name.endswith(_MESSAGE_SUFFIXES) or name in _MESSAGE_SPECIAL)
]
