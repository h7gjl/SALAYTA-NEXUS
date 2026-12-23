# NEXUS CORE API v1 — read-only FTP bridge v0.4.0

This is an authenticated local API with a read-only PS4 FTP directory inventory adapter. It requires Node.js 18+ and the basic-ftp dependency.

## Start

1. Install Node.js 18 or later on a trusted host.
2. Set `NEXUS_CORE_TOKEN` to a random secret of at least 24 characters.
3. Keep `NEXUS_HOST=127.0.0.1` for local-only testing.
4. Run `npm install` and then `npm start` from the `core` directory.

For LAN access, bind to the host's LAN IP and set `NEXUS_ALLOWED_ORIGIN` to the exact origin serving the web UI. Do not expose this service to the public internet.

## Endpoints

- `GET /health` — public liveness only; no sensitive device information.
- `GET /api/v1/status` — bearer-token protected service status.
- `GET /api/v1/game` — configured GTA V target profile, explicitly marked as not detected.
- `GET /api/v1/capabilities` — implemented and unavailable capabilities.
- `GET /api/v1/ps4/scan-status` — status of the latest in-memory FTP scan.
- `POST /api/v1/ps4/scan` — authenticated, read-only directory inventory. JSON body: `{ "host": "192.168.1.50", "port": 2121, "user": "anonymous", "password": "" }`.

## PS4 FTP adapter

The adapter accepts private IPv4 addresses only and uses the configured FTP port (default 2121). It lists only these fixed directories:

- `/data/GoldHEN/plugins`
- `/data/GoldHEN/cheats`
- `/data/XeMoNet`

The adapter returns names, entry types, sizes, and modification timestamps. It does not download file contents, upload, delete, rename, load plugins, or execute commands. FTP credentials are used for that request only and are not written to disk; the last successful inventory is held in memory until the core restarts.

FTP is unencrypted. Use only on a trusted private LAN. The Node.js host must be able to reach the PS4 FTP service, and the web UI origin must be explicitly allowed through `NEXUS_ALLOWED_ORIGIN`.

## Current limitations

This adapter is implemented but has **not yet been verified against a real PS4**. FTP directory listing does not expose system temperature, running game process state, GoldHEN runtime state, or protected telemetry. A successful FTP scan proves only that the FTP service responded and allowed the listed directories to be read.
## Security

- Loopback binding by default.
- Bearer-token authentication for all API routes except `/health`.
- Constant-time token comparison.
- Exact-origin CORS allowlist for LAN use.
- Read-only FTP listing only; no arbitrary command or remote file write endpoint.
- No credentials are persisted by the web UI.


## Web UI integration (v0.3.0)

The dashboard's **Connect & check** action now requests:
1. `GET /health` for service liveness.
2. `GET /api/v1/status` for authenticated bridge/device-adapter status.
3. `GET /api/v1/capabilities` for the implemented/unavailable feature list.
4. `GET /api/v1/game` for the configured GTA V target profile.

A successful API connection is not proof of PS4 connectivity. The UI explicitly reports that the adapter is not implemented and that the GTA V title/version values are project configuration, not live detection.


## FTP scan UI (v0.4.0)

The Files section sends the PS4 LAN IP, FTP port, and optional FTP credentials to `POST /api/v1/ps4/scan`. The UI displays only returned directory metadata. FTP credentials are not persisted by the core.
