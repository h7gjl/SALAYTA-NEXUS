# NEXUS native PS4 core — implementation decision

Status: milestone 0 bootstrap PRX built and successfully loaded on the user's PS4 Pro (firmware 12.52 / GoldHEN 2.4b18.14). A read-only LAN API candidate is now being developed; it is not yet console-tested.

## Decision

Do not make the iPhone or iPad a required always-on server. The intended topology is:
- PS4: a small GoldHEN-compatible native component owns local diagnostics and the LAN control endpoint.
- iPhone: a browser-based control panel only; it sends authenticated requests while the console component is running.
- Optional desktop build host: used only to compile and package the PS4 component. It is not part of runtime operation.

The first native milestone should be a read-only diagnostic service, not a game-memory patcher and not a general remote shell.

## Candidate development stack

1. OpenOrbis PS4 Toolchain for homebrew compilation and packaging.
2. GoldHEN Plugins SDK for a GoldHEN PRX plugin integration.
3. LLVM/Clang toolchain required by the selected SDK release.
4. A reproducible build environment (CI or a supported Linux/macOS/Windows host).

References:
- OpenOrbis PS4 Toolchain: https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain
- GoldHEN Plugins SDK: https://github.com/GoldHEN/GoldHEN_Plugins_SDK
- PS4 payload SDK firmware notes: https://github.com/ps4-payload-dev/sdk

The PS4 payload SDK repository lists 12.50/12.52 among firmware versions with input offsets, but this is not proof that a NEXUS plugin built with a different SDK stack will work on the target console. Exact compatibility must be established by compiling and testing a minimal harmless plugin on the target firmware.

## Milestone 0 — build feasibility gate

Before writing device-specific calls, establish all of the following:
- Pin exact commits/releases of OpenOrbis, GoldHEN Plugins SDK, and LLVM.
- Build the SDK's own minimal sample without modifying it.
- Build a minimal NEXUS PRX that only initializes, writes a startup log, and exits cleanly.
- Confirm the correct GoldHEN plugin loading configuration for the installed GoldHEN version.
- Load it on a test console and verify startup/shutdown without crashes.
- Record the exact firmware, GoldHEN version, toolchain versions, build hashes, and logs.

If any gate fails, stop and fix the toolchain mismatch; do not proceed to network or filesystem features.

## Milestone 1 — safe local service

Only after Milestone 0 passes:
- Add a small HTTP service bound to the console's private LAN interface.
- Require a per-device pairing secret; never ship a shared default token.
- Expose only /health, /api/v1/status, and read-only diagnostic endpoints initially.
- Restrict requests to the local subnet and enforce request size/time limits.
- Do not expose arbitrary shell execution, arbitrary file paths, memory writes, or remote plugin loading.
- Keep the service opt-in and provide a clear disable/unload path.

## Milestone 2 — verified diagnostics

Add one capability at a time, with a source and timestamp for every value. FTP directory inventory can remain a fallback, but must not be presented as live GoldHEN state, game-process state, temperature, or other telemetry.

## Current implementation that remains useful

The existing web dashboard, authenticated API contract, and read-only FTP inventory module remain useful as a prototype/reference. The Node.js Core currently runs as a separate host process; it is not a PS4-native component. The FTP adapter has not been verified against the actual console.

## Explicit non-goals

- No bypass of multiplayer protections or Unmodded server rules.
- No public-session disruption or tools targeting other players.
- No arbitrary remote command shell.
- No claim of 12.52 compatibility until the minimal plugin is built and tested on that exact setup.

## Current blocker

A native PS4 binary cannot be responsibly produced by editing JavaScript files alone. It needs the selected PS4 toolchain, SDK headers/libraries, build system, and an actual target-device test. Repository-side planning can proceed without the user's input; hardware validation cannot be honestly claimed until a build is loaded on a PS4.