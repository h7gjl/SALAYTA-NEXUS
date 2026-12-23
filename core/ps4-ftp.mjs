import { Client } from "basic-ftp";

const ALLOWED_PATHS = [
  "/data/GoldHEN/plugins",
  "/data/GoldHEN/cheats",
  "/data/XeMoNet"
];

export function isPrivateIPv4(host) {
  const parts = String(host).split(".");
  if (parts.length !== 4 || parts.some(p => !/^\\d{1,3}$/.test(p))) return false;
  const n = parts.map(Number);
  if (n.some(x => x < 0 || x > 255)) return false;
  return n[0] === 10 ||
    (n[0] === 172 && n[1] >= 16 && n[1] <= 31) ||
    (n[0] === 192 && n[1] === 168);
}

export async function scanPs4Ftp({ host, port = 2121, user = "anonymous", password = "" }) {
  if (!isPrivateIPv4(host)) {
    throw new Error("PS4 address must be a private IPv4 address on your local network.");
  }
  if (!Number.isInteger(port) || port < 1 || port > 65535) {
    throw new Error("FTP port must be between 1 and 65535.");
  }
  if (typeof user !== "string" || user.length > 128 ||
      typeof password !== "string" || password.length > 256) {
    throw new Error("Invalid FTP credentials.");
  }

  const client = new Client(8000);
  client.ftp.verbose = false;
  const results = [];
  try {
    await client.access({ host, port, user, password, secure: false });
    for (const path of ALLOWED_PATHS) {
      try {
        const entries = await client.list(path);
        results.push({
          path,
          readable: true,
          entries: entries.slice(0, 250).map(entry => ({
            name: entry.name,
            type: entry.isDirectory ? "directory" : entry.isFile ? "file" : "other",
            size: Number.isFinite(entry.size) ? entry.size : null,
            modifiedAt: entry.modifiedAt instanceof Date && !Number.isNaN(entry.modifiedAt.valueOf())
              ? entry.modifiedAt.toISOString()
              : null
          }))
        });
      } catch {
        results.push({ path, readable: false, entries: [], note: "Directory unavailable or access denied." });
      }
    }
    return {
      connected: true,
      host,
      port,
      mode: "read_only_directory_inventory",
      paths: results,
      warning: "FTP is unencrypted. Use only on a trusted private LAN. No files are modified or downloaded."
    };
  } finally {
    client.close();
  }
}
