#!/usr/bin/env node
/**
 * SALAYTA NEXUS CORE — safe API scaffold.
 * Node.js 18+. This is NOT a PS4 driver and does not execute console commands.
 */
import http from "node:http";
import crypto from "node:crypto";

const VERSION = "0.2.0";
const HOST = process.env.NEXUS_HOST || "127.0.0.1";
const PORT = Number.parseInt(process.env.NEXUS_PORT || "8787", 10);
const TOKEN = process.env.NEXUS_CORE_TOKEN || "";
const ALLOWED_ORIGIN = process.env.NEXUS_ALLOWED_ORIGIN || "";

if (!Number.isInteger(PORT) || PORT < 1 || PORT > 65535) {
  throw new Error("NEXUS_PORT must be a valid TCP port");
}
if (!TOKEN || TOKEN.length < 24) {
  throw new Error("Set NEXUS_CORE_TOKEN to a random secret of at least 24 characters.");
}
if (HOST !== "127.0.0.1" && HOST !== "::1" && HOST !== "localhost" && !ALLOWED_ORIGIN) {
  throw new Error("For LAN binding, set NEXUS_ALLOWED_ORIGIN to the exact trusted UI origin.");
}

const startedAt = Date.now();
const json = (res, code, body) => {
  res.writeHead(code, { "Content-Type": "application/json; charset=utf-8", "Cache-Control": "no-store", "X-Content-Type-Options": "nosniff" });
  res.end(JSON.stringify(body));
};
const safeEqual = (a, b) => {
  const aa = Buffer.from(a);
  const bb = Buffer.from(b);
  return aa.length === bb.length && crypto.timingSafeEqual(aa, bb);
};
const server = http.createServer((req, res) => {
  const origin = req.headers.origin;
  if (origin && ALLOWED_ORIGIN && origin === ALLOWED_ORIGIN) {
    res.setHeader("Access-Control-Allow-Origin", ALLOWED_ORIGIN);
    res.setHeader("Vary", "Origin");
    res.setHeader("Access-Control-Allow-Headers", "Authorization, Content-Type");
    res.setHeader("Access-Control-Allow-Methods", "GET, OPTIONS");
  } else if (origin) {
    return json(res, 403, { error: "origin_not_allowed" });
  }
  if (req.method === "OPTIONS") { res.writeHead(204); return res.end(); }
  const url = new URL(req.url || "/", "http://localhost");
  if (req.method === "GET" && url.pathname === "/health") {
    return json(res, 200, { service: "SALAYTA NEXUS CORE", version: VERSION, status: "online", uptime_seconds: Math.floor((Date.now() - startedAt) / 1000) });
  }
  if (req.method !== "GET") return json(res, 405, { error: "method_not_allowed" });
  const auth = req.headers.authorization || "";
  const supplied = auth.startsWith("Bearer ") ? auth.slice(7) : "";
  if (!safeEqual(supplied, TOKEN)) return json(res, 401, { error: "unauthorized" });

  if (url.pathname === "/api/v1/status") {
    return json(res, 200, {
      service: "SALAYTA NEXUS CORE",
      version: VERSION,
      bridge: "online",
      device_adapter: "not_implemented",
      device_detected: false,
      telemetry: "unavailable",
      note: "The API scaffold is running. No PS4 hardware adapter is connected; no live console data is being reported."
    });
  }
  if (url.pathname === "/api/v1/game") {
    return json(res, 200, {
      target: { title_id: "CUSA00419", version: "01.57" },
      detected: false,
      source: "project_configuration",
      note: "Target values are configuration only, not detected game metadata."
    });
  }
  if (url.pathname === "/api/v1/capabilities") {
    return json(res, 200, {
      available: ["health", "authenticated_status", "target_profile"],
      unavailable: ["ps4_discovery", "temperature", "goldhen_plugin_state", "game_process", "file_inventory", "backup_restore"],
      reason: "A verified PS4-specific adapter has not yet been implemented."
    });
  }
  return json(res, 404, { error: "not_found" });
});

server.listen(PORT, HOST, () => {
  console.log(`SALAYTA NEXUS CORE v${VERSION} listening on http://${HOST}:${PORT}`);
  console.log("PS4 adapter: NOT IMPLEMENTED — this service reports scaffold status only.");
});
server.on("error", (err) => { console.error(err); process.exitCode = 1; });
