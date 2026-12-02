# Release notes

This file covers the `unetpy` Python package published on [PyPI](https://pypi.org/project/unetpy/).

## [4.2.0] - 2026-12-02

### Added

- `UnetSocket` takes an optional `connector` keyword argument to connect through any fjagepy `Connector` instead of TCP, for example `UnetSocket(connector=SerialConnector("/dev/ttyUSB0", 115200))`. `hostname` now defaults to `"localhost"`.
- `serial` optional dependency, so `pip install "unetpy[serial]"` installs pyserial for `SerialConnector`.
- After the gateway reconnects, `UnetSocket` re-reads the local node address and, if it chose the service provider itself, chooses it again on the next send.

### Changed

- Requires Python 3.10 or newer, since fjagepy 3.1.0 does.
- Updated fjagepy requirement to `>=3.1.0,<4`. This brings back subscriptions after a reconnect, so `UnetSocket` keeps receiving datagrams and parameter changes after the connection drops and comes back.
- Message classes are now `Message` subclasses registered with fjagepy's `@message` decorator instead of `MessageClass()`, so importing unetpy no longer triggers fjagepy deprecation warnings. Names, keyword arguments and the class hierarchy are unchanged.
- `getLocalAddress()` returns the cached local address, which is kept up to date by parameter change notifications, instead of querying the node every time.
- Parameter reads on agents (for example `phy.MTU`) use fjagepy's default request timeout, which is 1 s since fjagepy 2.2.0 (it was 10 s).

### Fixed

- An exception in an `onParamChange()` callback no longer stops all later parameter change callbacks.
- `receive()` no longer fails when the node has no `NODE_INFO` agent. It then receives only broadcast datagrams.

## [4.1.1] - 2026-07-22

### Added

- `DatagramTransmissionNtf` message class. `TxFrameNtf` now extends it.

### Changed

- Raised `UnetSocket.REQUEST_TIMEOUT` from 1000 ms to 5000 ms to match the Java/Groovy UnetSocket. It bounds the wait for a send request's AGREE and for `host()` address resolution, but no longer the wait for a send to complete.

### Fixed

- In `BLOCKING` mode, and in `SEMI_BLOCKING` mode when reliability is requested, `send()` now waits without a timeout for the first notification about the request. It returns `True` for a delivery or transmission notification and `False` otherwise. Before this, a reliable send in `SEMI_BLOCKING` mode only recognised `RemoteSuccessNtf` and `RemoteFailureNtf`, and sends taking longer than 1 s were reported as failures.

## [4.1.0] - 2026-04-27

### Added

- `UnetSocket.NON_BLOCKING`, `UnetSocket.BLOCKING` and `UnetSocket.SEMI_BLOCKING` constants for timeouts and send modes.
- `RouteInfo.Operation` enum (`CREATE`, `CHANGE`, `DELETE`).
- `py.typed` marker, so type checkers such as mypy use the package's type hints.

### Changed

- `Priority`, `Robustness` and `RouteInfo` are now exported from the top-level `unetpy` package along with the other constants.
- `Topics`, `Protocol`, `Address`, `ReservationStatus`, `Priority` and `Robustness` are now enums. `Priority`, `Robustness` and `ReservationStatus` values are now the UnetStack names (for example `"NORMAL"`) instead of integers, and `setPriority()` and `setRobustness()` accept either the enum or its string value.
- Updated fjagepy requirement to `>=2.1.2,<3`.

### Removed

- unetpy no longer adds a `SEMI_BLOCKING` attribute to fjagepy's `Gateway`. Use `UnetSocket.SEMI_BLOCKING` instead.

## [4.0.0] - 2026-04-01

### Added

- Support for the DATAGRAM topic used by UnetStack 6 and later. UnetSocket still subscribes to each DATAGRAM agent's topic for older UnetStack versions.
- Send controls on UnetSocket: `setSendMode()` (`NON_BLOCKING`, `SEMI_BLOCKING` (the default) and `BLOCKING`), `setTtl()`, `setPriority()`, `setRobustness()`, `setReliability()`, `setRoute()` and `setServiceProvider()`, each with a matching getter.
- Message metadata on UnetSocket: `setMimeType()`, `setMessageClass()`, `setRemoteRecipient()` and `setMailbox()`. Setting any of these sends the data as a `RemoteMessageReq`.
- `UnetSocket.onParamChange()` and `removeParamChangeCallback()` for callbacks on agent parameter changes.
- An optional per-call `timeout` argument to `UnetSocket.receive()`.
- Context manager support (`with UnetSocket(...) as sock:`).
- `to_gps()` and `to_local()` for converting between GPS and local coordinates.
- `Topics.DATAGRAM`, `Services.SCHEDULER`, and the `Priority` and `Robustness` constants (available from `unetpy.constants`).
- `RemoteMessageReq` and `RemoteMessageNtf` message classes. Remote messages now follow the UnetStack class hierarchy (for example, `RemoteTextReq` extends `RemoteMessageReq`, which extends `DatagramReq`).
- Logging through the standard `logging` module.
- API reference, installation and quickstart docs under `docs/`.

### Changed

- Rewrote the package as `src/unetpy` with separate `constants`, `messages`, `socket` and `unetutils` modules, built from `pyproject.toml`. Requires Python 3.9 or later.
- Updated fjagepy requirement to `>=2.0.2,<3`.
- `UnetSocket.receive()` only returns datagrams addressed to the local node or broadcast. UnetSocket caches the local node address and keeps it up to date using parameter change notifications.
- When no service provider is set, `send()` tries `Services.REMOTE` before TRANSPORT, ROUTING, LINK, PHYSICAL and DATAGRAM.
- `send()` only accepts `DatagramReq` messages, not other message types.
- `BeaconReq` refers to `org.arl.unet.phy.BeaconReq` again.
- Replaced the unittest suite with a pytest suite that runs against the UnetStack simulator.

### Removed

- `UnetSocket.cancel()`. A blocking `receive()` cannot currently be cancelled, so use a timeout instead.
- The numpy dependency.
- `setup.py`, the `txdata.py` and `rxdata.py` samples, and the Python gateway tutorial notebook.

## [3.1.3] - 2025-10-08

### Added

- `Services.DEVICE_INFO` and `Services.DOA`.

### Changed

- Updated fjagepy requirement to `>=1.7.2,<2`.
- The README is now Markdown (`README.md`) and is used as the PyPI description.
- Added Python 3.7 to 3.10 classifiers.
- `txdata.py` and `rxdata.py` use argparse and make the port optional.

### Fixed

- Renamed the misspelled `UnetSocket.disconnnect()` to `disconnect()`.

## [3.1.2] - 2021-05-05

_Versions up to and including this one were published from [org-arl/unet-contrib](https://github.com/org-arl/unet-contrib). 3.1.0 to 3.1.2 came from `unetsocket/python/`, and 1.3b3 to 3.0.3 came from `contrib/Unet-Python-API/`._

### Added

- `RefuseRsp` and `FailureNtf` message classes.

### Changed

- Updated fjagepy requirement to `>=1.7.2`.

### Fixed

- `UnetSocket.cancel()` now actually stops a blocking `receive()`.

## [3.1.1] - 2020-10-09

### Added

- `LinkStatusNtf` message class, and the `RespondReq` and `InterrogationNtf` localization messages.
- `txdata.py` and `rxdata.py` sample scripts.
- Tests and a Makefile that run them against the UnetStack community simulator.

### Changed

- `RangeReq`, `RangeNtf` and `BeaconReq` now map to `org.arl.unet.localization` classes instead of `org.arl.unet.phy`.
- Rewrote `UnetSocket.receive()` to wait on the gateway directly. `cancel()` now wakes the gateway instead of setting a flag.
- `UnetSocket.send()` returns `False` when no destination is given and the socket is not connected.

## [3.1.0] - 2020-04-05

### Added

- `UnetSocket.agentsForService()`.

### Changed

- Parameter handling (`ParameterReq`, `ParameterRsp`, and AgentID parameter access and pretty-printing) now comes from fjagepy instead of unetpy.
- `Services` extends fjagepy's `Services`, so fjåge services such as `SHELL` are available too.
- `Topics.PARAMCHANGE` and `Topics.LIFECYCLE` are now topic name strings.
- Updated fjagepy requirement to `>=1.7.0`.
- The package source moved to `unetsocket/python/` in unet-contrib.

### Removed

- `Topics.ABNORMAL_TERMINATION`. Use `Topics.LIFECYCLE` instead.

## [3.0.3] - 2019-09-24

### Changed

- unetpy now adds parameter access, indexing and pretty-printing directly to fjagepy's `AgentID`, and uses fjagepy's `Gateway` as is.
- Added docstrings for `Services`, `UnetSocket` and `UnetSocket.cancel()`.

### Removed

- unetpy's own `Gateway` and `AgentID` subclasses.

## [3.0.2] - 2019-09-09

### Fixed

- `UnetSocket.send()` failed when given a `DatagramReq` instead of raw data.

## [3.0.1] - 2019-09-09

These changes are relative to 3.0a1.

### Added

- UnetSocket, a socket-style API for sending and receiving datagrams: `bind()`, `connect()`, `send()`, `receive()`, `cancel()`, `setTimeout()`, `host()`, `getLocalAddress()`, `agentForService()`, `agent()` and `getGateway()`.
- Predefined message classes for UnetStack messages (unet, net, phy, addr, bb, mac, remote, scheduler and state packages).
- `Protocol`, `Topics`, `ReservationStatus` and `Address` constants.
- Agent pretty-printing shows a title (or the agent name) and a description above the parameters.

### Changed

- `Gateway` replaces `UnetGateway` and follows the fjagepy 1.6 API. The `AgentID` constructor is now `AgentID(name, is_topic, owner)`.
- `ParameterReq` and `ParameterRsp` are now plain message classes.
- Updated fjagepy requirement to `>=1.6`.
- Updated the Python gateway tutorial notebook for the new API.

### Removed

- `UnetGateway`.

## [3.0] - 2019-01-24

### Changed

- Rebuilt on fjagepy 1.5. Message classes are created with fjagepy's `MessageClass`, and everything from fjagepy is re-exported from `unetpy`.
- `get()` and `parameters()` are now module-level functions instead of `ParameterRsp` methods.
- Updated fjagepy requirement to `>=1.5.2`.
- Updated the Python gateway tutorial notebook for fjagepy 1.5.

### Removed

- The `unetpy.org_arl_unet`, `unetpy.org_arl_unet_bb` and `unetpy.org_arl_unet_phy` submodules, their hand-written message classes and the `Physical` constants. Only `ParameterReq` and `ParameterRsp` are still defined.

## [3.0a1] - 2019-02-21

### Changed

- Pinned fjagepy requirement to `==1.5.2a2`.

## [3.0a0] - 2019-02-15

This pre-release was published after 3.0, and its changes are relative to 3.0.

### Added

- String and IPython representations for `ParameterReq` and `ParameterRsp`.

### Changed

- `get()` and `parameters()` are `ParameterRsp` methods again.
- Parameter values of unknown Java classes are returned as generic objects that print as `ClassName(...)`.
- Pinned fjagepy requirement to `==1.5.2a1`.
- Marked the package as Production/Stable.

### Fixed

- Reading agent parameters as attributes failed.

## [1.3b7] - 2018-10-01

### Changed

- Updated fjagepy requirement to `>=1.4.2b5`.

## [1.3b6] - 2018-09-25

### Added

- `RxFrameStartNtf` and `BadFrameNtf` message classes.
- `RangeNtf.getRange()` and `RangeNtf.getOffset()`.

### Changed

- Added numpy (`>=1.11`) as a dependency.
- Updated fjagepy requirement to `>=1.4.2b4`.

### Fixed

- String representation of `TxFrameReq` and `RxFrameNtf` failed when the data was a numpy array.

## [1.3b5] - 2018-06-25

### Fixed

- `Physical.CONTROL` and `Physical.DATA` now match the UnetStack frame types (1 and 2).

## [1.3b4] - 2018-06-24

### Added

- `TxFrameNtf` message class.
- Python gateway tutorial notebook, linked from the README.

### Changed

- `RxFrameNtf` now extends `DatagramNtf`.
- Updated fjagepy requirement to `>=1.4.2b3`.

### Fixed

- `TxFrameNtf` could not be created because of an error in its constructor, and it had no string representation.

## [1.3b3] - 2018-05-24

### Added

- First release on PyPI. Provides `UnetGateway`, a fjagepy gateway whose `AgentID`s support reading and setting parameters as attributes, indexed parameters (`agent[index]`) and the `<<` request operator.
- `Services` constants and message classes for parameters (`ParameterReq`, `ParameterRsp`), datagrams (`DatagramReq`, `DatagramNtf`), the physical layer (`TxFrameReq`, `RxFrameNtf`, `RangeReq`, `RangeNtf`, `Physical`) and baseband (`TxBasebandSignalReq`, `RxBasebandSignalNtf`, `RecordBasebandSignalReq`).
- IPython pretty-printing for messages and agents.
- Requires fjagepy `>=1.4.2b2`.

[4.2.0]: https://github.com/org-arl/unetsockets/releases/tag/unetpy-v4.2.0
[4.1.1]: https://github.com/org-arl/unetsockets/releases/tag/unetpy-v4.1.1
[4.1.0]: https://github.com/org-arl/unetsockets/releases/tag/unetpy-v4.1.0
[4.0.0]: https://github.com/org-arl/unetsockets/releases/tag/unetpy-v4.0.0
[3.1.3]: https://github.com/org-arl/unetsockets/releases/tag/unetpy-v3.1.3
