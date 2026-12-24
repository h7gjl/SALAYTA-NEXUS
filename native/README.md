# SALAYTA NEXUS PS4 native core

## Current safe baseline

The current PRX is intentionally restored to the device-tested lifecycle-only implementation.

- No SceNet initialization or networking imports.
- No sockets, network pools, or worker threads.
- No filesystem reads/writes.
- No game memory access, hooks, shell, or remote commands.
- Startup notification and clean plugin load/unload only.

The previous network candidate was withdrawn after the user observed the PS4 powering off during GoldHEN activation with that candidate installed. Source review identified SceNet initialization/pool creation and the network worker thread as the primary suspected area, but no console crash log was available to isolate the exact failing call.

A successful CI build is not a device stability test. The network feature remains disabled until it is redesigned in isolated stages and validated on the target PS4 Pro (12.52 / GoldHEN 2.4b18.14).

## Validation gate

1. Build the safe baseline.
2. Verify the PRX has no SceNet dependency/imports.
3. Only after static verification, consider a controlled device test.
4. Reintroduce networking only after a separate minimal SceNet test can be independently loaded and unloaded safely.
