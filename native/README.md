# SALAYTA NEXUS PS4 native core

The native GoldHEN plugin now has two stages:

## Verified on the target console

- Milestone 0 bootstrap PRX compiled successfully.
- The user loaded it on a PS4 Pro running firmware 12.52 / GoldHEN 2.4b18.14.
- The user confirmed the startup notification appeared and the console remained stable.
- This verifies plugin loading/lifecycle initialization on that setup; it does not yet verify network functions.

## Read-only LAN API — build candidate

The next PRX candidate adds an opt-in, authenticated, read-only HTTP listener:

- TCP port: `17841`
- `GET /health`
- `GET /api/v1/status`
- Only RFC1918 private-LAN client addresses are accepted.
- All non-OPTIONS requests require a Bearer token.
- Only GET and OPTIONS are accepted. No file operations, game-memory access, shell, or remote commands.
- The listener does not start unless a valid pairing token exists at:
  `/data/GoldHEN/plugins/salayta_nexus.token`
- The token must be 32–64 hexadecimal characters. Keep it private and do not expose port 17841 to the public internet.

Example token file content (replace this with a unique random value; do not copy this example literally):

```text
0123456789abcdef0123456789abcdef
```

The endpoint currently reports plugin/service status only. It does not claim to report live GTA V process state, temperature, memory, or other telemetry.

## Build and test

Workflow: `.github/workflows/build-ps4-prx.yml`.

A successful CI build proves compilation only. The read-only LAN candidate still requires:
1. successful CI build,
2. controlled installation and load on the target console,
3. confirmation that the network listener starts only when the token file is present,
4. authenticated tests from a device on the same private LAN,
5. unload/restart stability check.

Do not replace the currently working bootstrap PRX until the new candidate passes CI review. The current candidate is not yet approved for installation.
