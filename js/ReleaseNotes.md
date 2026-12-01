# Release notes

This file covers the [`unetjs`](https://www.npmjs.com/package/unetjs) npm package, the JavaScript implementation of UnetSocket. The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

Releases before 3.2.0 were developed in [org-arl/unet-contrib](https://github.com/org-arl/unet-contrib/tree/master/unetsocket/js).

## [6.1.0] - 2026-07-24

### Changed

- Updated fjage.js to 2.4.0.

## [6.0.1] - 2026-07-22

### Added

- `AgentLifecycleNtf`, `AgentStartNtf`, `AgentTerminationNtf`, `ProgressNtf`, `RemoteMessageReq` and `RemoteMessageNtf` in `UnetMessages`.

### Changed

- The send mode constants are now `UnetSocket.NON_BLOCKING` (0), `UnetSocket.BLOCKING` (-1) and `UnetSocket.SEMI_BLOCKING` (-2). `SEMI_BLOCKING` is still the default.
- In `NON_BLOCKING` mode, `send()` now returns as soon as the request is sent, without waiting for the provider to agree.
- In `BLOCKING` mode, and in `SEMI_BLOCKING` mode when reliability is requested, `send()` now waits without a timeout for the first notification about the request. It returns `true` for a transmission or delivery notification and `false` otherwise.
- Increased the request timeout from 1 s to 5 s.
- Message classes in `UnetMessages` now follow the UnetStack class hierarchy. For example, `TxFrameNtf` extends `DatagramTransmissionNtf`, `RemoteSuccessNtf` extends `DatagramDeliveryNtf`, `RemoteFailureNtf` extends `DatagramFailureNtf`, `DatagramTraceReq` extends `DatagramReq`, and `AbnormalTerminationNtf` extends `AgentLifecycleNtf`.
- Updated fjage.js to 2.3.1.

### Removed

- `DatagramProgressNtf` and `RemoteDeliveryNtf` from `UnetMessages`.

### Fixed

- Creating a UnetSocket no longer fails when the node has no DATAGRAM service providers.

## [6.0.0] - 2026-04-01

### Added

- UnetSocket now subscribes to the DATAGRAM topic, so it receives datagrams from UnetStack 5.2.0 and later. It still subscribes to the DATAGRAM service providers for older UnetStack versions.
- `UnetTopics` export with the `PARAMCHANGE`, `LIFECYCLE` and `DATAGRAM` topics.
- `onParamChange()` and `removeParamChange()` on UnetSocket, which register callbacks for parameter changes.
- Socket-level datagram settings applied to every `send()`: `setTTL()`, `setPriority()`, `setReliability()`, `setRoute()`, `setMimeType()`, `setRemoteRecipient()`, `setMailbox()` and `setMessageClass()`, each with a matching getter.
- `setServiceProvider()` and `getServiceProvider()`, which force sends through a specific agent.
- `setSendMode()` and `getSendMode()` with `UnetSocket.NON_BLOCKING`, `UnetSocket.SEMI_BLOCKING` (default) and `UnetSocket.BLOCKING`. Depending on the mode, `send()` can wait for a transmission or delivery notification.
- `DatagramTransmissionNtf` and `RemoteDeliveryNtf` in `UnetMessages`.

### Changed

- `send()` now tries REMOTE service providers first, then TRANSPORT, ROUTING, LINK, PHYSICAL and DATAGRAM. It resolves the provider again on each send and picks one at random when several provide the same service.
- Passing a `DatagramReq` to `send()` is deprecated and logs a warning once. `send()` fills in a missing `to` or `protocol` from the socket defaults.
- `receive()` now only returns datagrams addressed to the local node or broadcast, and it accepts any `DatagramNtf` subclass.
- UnetSocket's internal state is now private (for example `gw` became `_gw`). Use `getGateway()` to get the underlying Gateway.
- Package metadata now points to the org-arl/unetsockets repository.

### Removed

- `CachingGateway` and `CachingAgentID`.

## [5.1.0] - 2026-03-25

### Added

- The fjage.js messages `PutFileReq`, `GetFileReq`, `GetFileRsp` and `ShellExecReq` are now available in `UnetMessages`.

### Changed

- Updated fjage.js to 2.3.0.

## [5.0.1] - 2025-09-10

### Changed

- Updated fjage.js to 2.2.2.

## [5.0.0] - 2025-09-10

### Changed

- Updated fjage.js to 2.2.1.

### Removed

- The `caching` parameter of `UnetSocket.agentForService()`, `agentsForService()` and `agent()`. Use `CachingGateway` for parameter caching.

### Fixed

- `UnetSocket.agentsForService()` threw a `TypeError` since 2.0.0. It now returns the list of agents.

## [4.0.2] - 2025-05-19

### Changed

- Rebuilt the bundles with fjage.js 2.1.0.

## [4.0.1] - 2025-05-14

### Changed

- Updated the fjage.js dependency to 2.1.0. The bundles were not rebuilt and still contain fjage.js 2.0.0.

## [4.0.0] - 2025-04-30

### Changed

- Updated fjage.js to 2.0.0. The gateway now tells the master container which agents and topics it subscribes to, and the container forwards only those messages. This needs fjåge 2.0.0 or later on the UnetStack node and does not work with fjåge 1.x.
- The fjage.js version is now pinned exactly.

## [3.2.4] - 2025-04-15

### Changed

- Updated fjage.js to 1.13.9.

## [3.2.3] - 2025-04-15

### Changed

- Rebuilt the bundles with fjage.js 1.13.8.

## [3.2.2] - 2025-04-15

### Added

- `TxSWiG1FrameReq` in `UnetMessages`.

### Changed

- `TxJanusFrameReq` is now a subclass of `TxFrameReq`.
- Updated the fjage.js dependency to 1.13.8. The bundles still contain fjage.js 1.13.7.

## [3.2.1] - 2025-01-31

### Changed

- Updated fjage.js to 1.13.7.

## [3.2.0] - 2025-01-14

### Added

- `RxSWiG1FrameNtf` in `UnetMessages`.

### Changed

- `RxJanusFrameNtf` is now a subclass of `RxFrameNtf`.
- Rebuilt the bundles with fjage.js 1.13.5.

[6.1.0]: https://github.com/org-arl/unetsockets/releases/tag/unetjs-v6.1.0
[6.0.1]: https://github.com/org-arl/unetsockets/releases/tag/unetjs-v6.0.1
[6.0.0]: https://github.com/org-arl/unetsockets/releases/tag/unetjs-v6.0.0
[5.1.0]: https://github.com/org-arl/unetsockets/releases/tag/unetjs-v5.1.0
[5.0.1]: https://github.com/org-arl/unetsockets/releases/tag/unetjs-v5.0.1
[5.0.0]: https://github.com/org-arl/unetsockets/releases/tag/unetjs-v5.0.0
[4.0.2]: https://github.com/org-arl/unetsockets/releases/tag/unetjs-v4.0.2
[4.0.1]: https://github.com/org-arl/unetsockets/releases/tag/unetjs-v4.0.1
[4.0.0]: https://github.com/org-arl/unetsockets/releases/tag/unetjs-v4.0.0
[3.2.4]: https://github.com/org-arl/unetsockets/releases/tag/unetjs-v3.2.4
[3.2.3]: https://github.com/org-arl/unetsockets/releases/tag/unetjs-v3.2.3
[3.2.2]: https://github.com/org-arl/unetsockets/releases/tag/unetjs-v3.2.2
[3.2.1]: https://github.com/org-arl/unetsockets/releases/tag/unetjs-v3.2.1
[3.2.0]: https://github.com/org-arl/unetsockets/releases/tag/unetjs-v3.2.0
