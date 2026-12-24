# SALAYTA NEXUS

**A GTA V diagnostics and control workspace for PS4.**

SALAYTA NEXUS is being developed for a PS4 environment with a mobile-friendly control panel. The first milestone is a responsive web interface; real console operations will require a separately implemented and verified local device core.

## Current status

- **v0.4.0 — read-only PS4 FTP bridge:** the web UI can request an authenticated inventory of three allowlisted PS4 folders through the local NEXUS CORE. This is directory listing only; no file writes, downloads, plugin loading, or command execution.
- **PS4 integration status:** a read-only FTP adapter is implemented in code but has not yet been run against a real console. It can list `/data/GoldHEN/plugins`, `/data/GoldHEN/cheats`, and `/data/XeMoNet` when FTP is enabled and reachable on the same LAN. It does not read temperatures, process state, or protected telemetry.
- **Target environment supplied for development:** PS4 Pro, system software 12.52, GoldHEN 2.4b18.14, GTA V CUSA00419 v01.57. These are target values, not live-verified device data.

## Native bootstrap status

A minimal GoldHEN plugin source and GitHub Actions build workflow now exist under `native/ps4-plugin/` and `.github/workflows/build-ps4-prx.yml`. The plugin only logs load/unload and shows a static notification. It does not access game memory, install hooks, open network ports, or modify files. A successful build will prove compilation only; target-console compatibility still requires an on-device test.

## Modules planned

1. **NEXUS WEB** — mobile-friendly interface for iPhone and supported PS4 browsers.
2. **NEXUS CORE** — a local, authenticated bridge for supported diagnostics and file operations.
3. **Diagnostics** — verified device and plugin status, logs, and health information where supported.
4. **Game files** — inventory, compatibility checks, and safe backup/restore workflows.
5. **GTA V LAB** — documented offline testing and private sessions the operator is authorized to manage.

## Run the preview

Open `index.html` in a modern browser. No build tools or dependencies are required.

## Safety and scope

The project is intended for diagnostics and authorized local/private testing. It will not implement bypasses for multiplayer protections or tools designed to disrupt public sessions or affect other players.

## Roadmap

- [x] Initial responsive UI preview
- [x] Authenticated Node.js API scaffold (no PS4 adapter yet)
- [x] UI reads authenticated status, capabilities, and configured GTA V profile
- [x] Read-only FTP adapter and UI scan for three allowlisted PS4 directories
- [x] Private IPv4 validation and no-write/no-download FTP policy
- [x] Arabic/English interface toggle
- [x] Define the native PS4 core architecture and build-feasibility gates (planning only; no native binary built)
- [x] Add a harmless native GoldHEN bootstrap source and automated PRX build workflow
- [x] CI build completed successfully for the safe bootstrap PRX (compilation/package verification only)
- [ ] Verify the generated PRX loads and displays its own notification on the exact PS4 12.52 / GoldHEN 2.4b18.14 target; CI success does not prove runtime loading
- [ ] Define and document the local-core protocol after the native plugin gate passes
- [ ] Run and verify read-only FTP discovery against the target PS4
- [ ] Add verified diagnostics and log collection
- [ ] Add safe file inventory and backup workflows
- [ ] Test against the stated PS4/GTA V target environment

## License

No license has been selected yet. All rights remain with the repository owner until a license is added.
