import test from "node:test";
import assert from "node:assert/strict";
import { isPrivateIPv4 } from "../ps4-ftp.mjs";

test("accepts RFC1918 private IPv4 ranges", () => {
  for (const ip of ["10.0.0.1", "172.16.0.2", "172.31.255.254", "192.168.1.50"]) {
    assert.equal(isPrivateIPv4(ip), true, ip);
  }
});

test("rejects public, malformed, and out-of-range addresses", () => {
  for (const ip of ["8.8.8.8", "172.15.0.1", "172.32.0.1", "192.167.1.1", "127.0.0.1", "localhost", "192.168.1", "192.168.1.999", "::1"]) {
    assert.equal(isPrivateIPv4(ip), false, ip);
  }
});
