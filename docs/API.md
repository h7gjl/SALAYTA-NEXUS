# NEXUS CORE API v1 (scaffold) — UI integration v0.3.0

This is an authenticated API skeleton, not a PS4 integration. It uses Node.js 18+ and built-in modules only.

## Start

1. Install Node.js 18 or later on a trusted host.
2. Set `NEXUS_CORE_TOKEN` to a random secret of at least 24 characters.
3. Keep `NEXUS_HOST=127.0.0.1` for local-only testing.
4. Run `npm start` from the `core` directory.

For LAN access, bind to the host's LAN IP and set `NEXUS_ALLOWED_ORIGIN` to the exact origin serving the web UI. Do not expose this service to the public internet.

## Endpoints

- `GET /health` — public liveness only; no sensitive device information.
- `GET /api/v1/status` — bearer-token protected service status.
- `GET /api/v1/game` — configured GTA V target profile, explicitly marked as not detected.
- `GET /api/v1/capabilities` — implemented and unavailable capabilities.

## Current limitations

The PS4 adapter is deliberately unimplemented. This service does not discover a console, read temperatures, inspect GoldHEN, enumerate files, load plugins, or execute commands. The target title/version are configuration values only. A real adapter must be separately designed and verified against the actual PS4 12.52 / GoldHEN 2.4b18.14 environment before those capabilities can be enabled.

## Security

- Loopback binding by default.
- Bearer-token authentication for all API routes except `/health`.
- Constant-time token comparison.
- Exact-origin CORS allowlist for LAN use.
- GET-only API; no arbitrary command or write endpoint.
- No credentials are persisted by the web UI.


## Web UI integration (v0.3.0)

The dashboard's **Connect & check** action now requests:
1. `GET /health` for service liveness.
2. `GET /api/v1/status` for authenticated bridge/device-adapter status.
3. `GET /api/v1/capabilities` for the implemented/unavailable feature list.
4. `GET /api/v1/game` for the configured GTA V target profile.

A successful API connection is not proof of PS4 connectivity. The UI explicitly reports that the adapter is not implemented and that the GTA V title/version values are project configuration, not live detection.
