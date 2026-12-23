#!/usr/bin/env node
/**
 * SALAYTA NEXUS CORE — authenticated API with a read-only PS4 FTP inventory bridge.
 * Node.js 18+. FTP support inventories allowlisted directories only; it cannot execute console commands.
 */
import http from "node:http";
import crypto from "node:crypto";
import { scanPs4Ftp } from "./ps4-ftp.mjs";

const VERSION = "0.4.0";
const HOST = process.env.NEXUS_HOST || "127.0.0.1";
const PORT = Number.parseInt(process.env.NEXUS_PORT || "8787", 10);
const TOKEN = process.env.NEXUS_CORE_TOKEN || "";
const ALLOWED_ORIGIN = process.env.NEXUS_ALLOWED_ORIGIN || "";
let lastPs4Scan = null;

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
  res.writeHead(code, {
    "Content-Type": "application/json; charset=utf-8",
    "Cache-Control": "no-store",
    "X-Content-Type-Options": "nosniff"
  });
  res.end(JSON.stringify(body));
};
const safeEqual = (a, b) => {
  const aa = Buffer.from(a);
  const bb = Buffer.from(b);
  return aa.length === bb.length && crypto.timingSafeEqual(aa, bb);
};
const readJson = async req => {
  let raw = "";
  for await (const chunk of req) {
    raw += chunk;
    if (raw.length > 4096) throw new Error("request_too_large");
  }
  try { return JSON.parse(raw || "{}"); }
  catch { throw new Error("invalid_json"); }
};
const server = http.createServer(async (req, res) => {
  const origin = req.headers.origin;
  if (origin && ALLOWED_ORIGIN && origin === ALLOWED_ORIGIN) {
    res.setHeader("Access-Control-Allow-Origin", ALLOWED_ORIGIN);
    res.setHeader("Vary", "Origin");
    res.setHeader("Access-Control-Allow-Headers", "Authorization, Content-Type");
    res.setHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
  } else if (origin) {
    return json(res, 403, { error: "origin_not_allowed" });
  }
  if (req.method === "OPTIONS") { res.writeHead(204); return res.end(); }

  const url = new URL(req.url || "/", "http://localhost");
  if (req.method === "GET" && url.pathname === "/health") {
    return json(res, 200, {
      service: "SALAYTA NEXUS CORE",
      version: VERSION,
      status: "online",
      uptime_seconds: Math.floor((Date.now() - startedAt) / 1000)
    });
  }

  const auth = req.headers.authorization || "";
  const supplied = auth.startsWith("Bearer ") ? auth.slice(7) : "";
  if (!safeEqual(supplied, TOKEN)) return json(res, 401, { error: "unauthorized" });

  if (req.method === "GET" && url.pathname === "/api/v1/status") {
    return json(res, 200, {
      service: "SALAYTA NEXUS CORE",
      version: VERSION,
      bridge: "online",
      device_adapter: "ps4_ftp_read_only",
      device_detected: Boolean(lastPs4Scan?.connected),
      telemetry: "unavailable",
      last_scan_at: lastPs4Scan?.scannedAt || null,
      note: "PS4 detection reflects the last successful FTP scan only. Temperature and process telemetry are not available."
    });
  }
  if (req.method === "GET" && url.pathname === "/api/v1/game") {
    return json(res, 200, {
      target: { title_id: "CUSA00419", version: "01.57" },
      detected: false,
      source: "project_configuration",
      note: "Target values are configuration only, not detected game metadata."
    });
  }
  if (req.method === "GET" && url.pathname === "/api/v1/capabilities") {
    return json(res, 200, {
      available: ["health", "authenticated_status", "target_profile", "ps4_ftp_directory_inventory"],
      unavailable: ["temperature", "goldhen_runtime_state", "game_process", "file_download", "file_write", "plugin_loading", "backup_restore"],
      reason: "The PS4 bridge is read-only FTP directory inventory. FTP does not expose protected system telemetry or runtime process state."
    });
  }
  if (req.method === "GET" && url.pathname === "/api/v1/ps4/scan-status") {
    return json(res, 200, {
      connected: Boolean(lastPs4Scan?.connected),
      scannedAt: lastPs4Scan?.scannedAt || null,
      result: lastPs4Scan?.result || null
    });
  }
  if (req.method === "POST" && url.pathname === "/api/v1/ps4/scan") {
    let body;
    try { body = await readJson(req); }
    catch (error) {
      return json(res, error.message === "request_too_large" ? 413 : 400, { error: error.message });
    }
    try {
      const result = await scanPs4Ftp({
        host: body.host,
        port: body.port === undefined || body.port === "" ? 2121 : Number(body.port),
        user: body.user === undefined ? "anonymous" : body.user,
        password: body.password === undefined ? "" : body.password
      });
      lastPs4Scan = { connected: true, scannedAt: new Date().toISOString(), result };
      return json(res, 200, result);
    } catch (error) {
      lastPs4Scan = null;
      const message = String(error?.message || "");
      const validation = message.includes("private IPv4") || message.includes("FTP port") || message.includes("credentials");
      return json(res, validation ? 400 : 502, {
        error: validation ? "invalid_scan_parameters" : "ftp_connection_failed",
        message: validation ? message : "Could not connect or list the approved PS4 FTP directories. Check the console IP, FTP service, port and network."
      });
    }
  }

  if (req.method !== "GET") return json(res, 405, { error: "method_not_allowed" });
  return json(res, 404, { error: "not_found" });
});

server.listen(PORT, HOST, () => {
  console.log(`SALAYTA NEXUS CORE v${VERSION} listening on http://${HOST}:${PORT}`);
  console.log("PS4 adapter: read-only FTP inventory for three allowlisted directories.");
});
server.on("error", err => { console.error(err); process.exitCode = 1; });
