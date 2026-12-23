# SALAYTA NEXUS PS4 bootstrap plugin

This directory contains the first native GoldHEN plugin milestone.

## What it does

- Exposes the standard GoldHEN plugin metadata.
- Logs a startup message from `plugin_load`.
- Displays a static notification when loaded.
- Logs a shutdown message from `plugin_unload`.

## What it deliberately does not do

No hooks, game-memory reads/writes, network listener, remote commands, file changes, or GTA V modifications. This is a harmless lifecycle/build proof only.

## Build

GitHub Actions workflow: `.github/workflows/build-ps4-prx.yml`.

The workflow uses the upstream GoldHEN plugin template, GoldHEN Plugins SDK, and OpenOrbis PS4 Toolchain. A successful CI artifact proves compilation only. It does not prove compatibility with PS4 firmware 12.52 / GoldHEN 2.4b18.14; that requires loading and unloading the PRX on the target console and checking logs.

The generated artifact is `salayta_nexus.prx`.
