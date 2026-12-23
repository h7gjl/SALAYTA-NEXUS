# SALAYTA NEXUS

**A GTA V diagnostics and control workspace for PS4.**

SALAYTA NEXUS is being developed for a PS4 environment with a mobile-friendly control panel. The first milestone is a responsive web interface; real console operations will require a separately implemented and verified local device core.

## Current status

- **v0.3.0 — connected API dashboard:** responsive dashboard, Arabic/English toggle, authenticated health/status/capabilities/game-profile checks, and explicit live-vs-configured status display.
- **Not connected to a PS4:** the local API scaffold authenticates and reports its own status only. It does not read console telemetry, inspect files, load plugins, or execute console commands.
- **Target environment supplied for development:** PS4 Pro, system software 12.52, GoldHEN 2.4b18.14, GTA V CUSA00419 v01.57. These are target values, not live-verified device data.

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
- [x] Arabic/English interface toggle
- [ ] Define and document the local-core protocol
- [ ] Implement authenticated read-only device discovery
- [ ] Add verified diagnostics and log collection
- [ ] Add safe file inventory and backup workflows
- [ ] Test against the stated PS4/GTA V target environment

## License

No license has been selected yet. All rights remain with the repository owner until a license is added.
