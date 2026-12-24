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


## GoldHEN loader behavior (source-audited)

The upstream GoldHEN Plugin Loader source was inspected at
`GoldHEN/GoldHEN_Plugins_Repository/plugin_src/plugin_loader/source/main.c`.

- The loader reads `/data/GoldHEN/plugins.ini` when a process is initialized through its `_init_env` hook; adding a plugin to `[default]` does not mean its startup notification must appear at the instant GoldHEN itself is activated.
- `[default]` entries are processed for every launched title/process; a matching Title ID section is processed for that title.
- The loader calls `sceKernelLoadStartModule`, resolves both `plugin_load` and `plugin_unload` with `sceKernelDlsym`, then calls `plugin_load`.
- `[settings] show_load_notification=true` controls the loader's separate aggregate “Loaded N plugin(s)” notification. It is not required for a plugin's own `NotifyStatic` call.
- A successful load is counted only when `plugin_load` returns zero. The loader logs distinct errors for a missing file, module-load failure, or missing exported callbacks.

This confirms the correct next diagnostic is to observe the loader result during an app/game launch, not to add speculative PRX code or alter other plugin entries. The target console's actual loader log is still required to identify a runtime failure.
