# NEXUS architecture — phase 01

## Components

- **Web UI:** static, responsive HTML/CSS/JavaScript. It must remain usable as a dashboard without pretending that a console is connected.
- **Local Core (planned):** a separate process/service running in an environment that can legitimately access the console. It owns device discovery, authentication, capability checks, and narrowly scoped operations.
- **Transport (to be decided):** local-network communication only after the core's runtime, supported PS4 interfaces, and authentication constraints are verified.

## Proposed API boundaries (not implemented)

- `GET /api/v1/status` — report bridge status and explicitly identify unavailable fields.
- `GET /api/v1/diagnostics` — return only measurements actually collected, each with timestamp and source.
- `GET /api/v1/logs?limit=...` — return bounded, redacted diagnostic log entries.
- `GET /api/v1/game` — return detected title ID/version only when verified.
- File inventory and backup endpoints must be read-only or reversible by default, with explicit confirmation for writes.

## Security requirements

- Bind to the local interface by default; do not expose the service to the public internet.
- Require pairing/authentication and rotate credentials.
- Validate paths against an explicit allowlist; reject traversal and arbitrary command execution.
- Use bounded requests, audit logs, and clear user confirmation for destructive actions.
- Never report simulated/demo values as live console telemetry.

## Compatibility gates

No PS4-specific API, plugin-loading capability, temperature sensor, or GoldHEN command is assumed available until verified on the exact target environment. The initial target supplied by the project owner is PS4 Pro / system 12.52 / GoldHEN 2.4b18.14 / GTA V CUSA00419 v01.57.
