# Messages

Pre-defined message classes for UnetStack communication.

## Import

```python
from unetpy import DatagramReq, DatagramNtf, RxFrameNtf
```

Pre-defined message classes for UnetStack communication.

This module defines a class for each standard UnetStack message. Each class
is registered with fjagepy under its Java class name, so incoming messages
are inflated into these classes, and fields can be given as keyword arguments
(for example `DatagramReq(to=31, data=[1, 2, 3])`).

Messages follow the UnetStack inheritance hierarchy. For example,
`RxFrameNtf` extends `DatagramNtf`, so `isinstance(rx, DatagramNtf)`
returns `True` for `RxFrameNtf` instances.

### Core (org.arl.unet)

| Message | Description |
|---------|-------------|
| `AbnormalTerminationNtf` | Notification message |
| `CapabilityListRsp` | Response message |
| `CapabilityReq` | Request message |
| `ClearReq` | Request message |
| `DatagramCancelReq` | Request message |
| `DatagramDeliveryNtf` | Notification message |
| `DatagramFailureNtf` | Notification message |
| `DatagramNtf` | Notification message |
| `DatagramProgressNtf` | Notification message |
| `DatagramReq` | Request message |
| `DatagramTransmissionNtf` | Notification message |
| `FailureNtf` | Notification message |
| `ParamChangeNtf` | Notification message |
| `RefuseRsp` | Response message |
| `TestReportNtf` | Notification message |


### Network (org.arl.unet.net)

| Message | Description |
|---------|-------------|
| `DatagramTraceReq` | Request message |
| `RouteDiscoveryNtf` | Notification message |
| `RouteDiscoveryReq` | Request message |
| `RouteTraceNtf` | Notification message |
| `RouteTraceReq` | Request message |


### Physical (org.arl.unet.phy)

| Message | Description |
|---------|-------------|
| `BadFrameNtf` | Notification message |
| `BadRangeNtf` | Notification message |
| `BeaconReq` | Request message |
| `ClearSyncReq` | Request message |
| `CollisionNtf` | Notification message |
| `FecDecodeReq` | Request message |
| `RxFrameNtf` | Notification message |
| `RxFrameStartNtf` | Notification message |
| `RxJanusFrameNtf` | Notification message |
| `SyncInfoReq` | Request message |
| `SyncInfoRsp` | Response message |
| `TxFrameNtf` | Notification message |
| `TxFrameReq` | Request message |
| `TxFrameStartNtf` | Notification message |
| `TxJanusFrameReq` | Request message |
| `TxRawFrameReq` | Request message |


### Address (org.arl.unet.addr)

| Message | Description |
|---------|-------------|
| `AddressAllocReq` | Request message |
| `AddressAllocRsp` | Response message |
| `AddressResolutionReq` | Request message |
| `AddressResolutionRsp` | Response message |


### Baseband (org.arl.unet.bb)

| Message | Description |
|---------|-------------|
| `BasebandSignal` |  |
| `RecordBasebandSignalReq` | Request message |
| `RxBasebandSignalNtf` | Notification message |
| `TxBasebandSignalReq` | Request message |


### Link (org.arl.unet.link)

| Message | Description |
|---------|-------------|
| `LinkStatusNtf` | Notification message |


### Localization (org.arl.unet.localization)

| Message | Description |
|---------|-------------|
| `InterrogationNtf` | Notification message |
| `RangeNtf` | Notification message |
| `RangeReq` | Request message |
| `RespondReq` | Request message |


### MAC (org.arl.unet.mac)

| Message | Description |
|---------|-------------|
| `ReservationAcceptReq` | Request message |
| `ReservationCancelReq` | Request message |
| `ReservationReq` | Request message |
| `ReservationRsp` | Response message |
| `ReservationStatusNtf` | Notification message |
| `RxAckNtf` | Notification message |
| `TxAckReq` | Request message |


### Remote (org.arl.unet.remote)

| Message | Description |
|---------|-------------|
| `RemoteExecReq` | Request message |
| `RemoteFailureNtf` | Notification message |
| `RemoteFileGetReq` | Request message |
| `RemoteFileNtf` | Notification message |
| `RemoteFilePutReq` | Request message |
| `RemoteMessageNtf` | Notification message |
| `RemoteMessageReq` | Request message |
| `RemoteSuccessNtf` | Notification message |
| `RemoteTextNtf` | Notification message |
| `RemoteTextReq` | Request message |


### Scheduler (org.arl.unet.scheduler)

| Message | Description |
|---------|-------------|
| `AddScheduledSleepReq` | Request message |
| `GetSleepScheduleReq` | Request message |
| `RemoveScheduledSleepReq` | Request message |
| `SleepScheduleRsp` | Response message |
| `WakeFromSleepNtf` | Notification message |


### State (org.arl.unet.state)

| Message | Description |
|---------|-------------|
| `ClearStateReq` | Request message |
| `SaveStateReq` | Request message |

