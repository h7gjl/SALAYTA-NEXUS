#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <ctype.h>
#include <orbis/Net.h>
#include <orbis/libkernel.h>
#include "plugin_common.h"

#define NEXUS_PORT 17841
#define TOKEN_PATH "/data/GoldHEN/plugins/salayta_nexus.token"
#define TOKEN_MIN 32
#define TOKEN_MAX 64
#define REQUEST_MAX 1536

attr_public const char *g_pluginName = "salayta_nexus";
attr_public const char *g_pluginDesc = "SALAYTA NEXUS Read-only LAN Core";
attr_public const char *g_pluginAuth = "SALAYTA";
attr_public uint32_t g_pluginVersion = 0x00000200; /* 2.00 */

static volatile int g_running = 0;
static OrbisNetId g_server_socket = -1;
static OrbisNetId g_client_socket = -1;
static int32_t g_net_pool = -1;
static OrbisPthread g_server_thread;
static char g_token[TOKEN_MAX + 2];
static int g_thread_started = 0;

static int is_hex_string(const char *s, size_t n) {
    size_t i;
    if (n < TOKEN_MIN || n > TOKEN_MAX) return 0;
    for (i = 0; i < n; ++i) if (!isxdigit((unsigned char)s[i])) return 0;
    return 1;
}

static int load_pairing_token(void) {
    FILE *f = fopen(TOKEN_PATH, "r");
    size_t n;
    if (!f) return -1;
    n = fread(g_token, 1, TOKEN_MAX + 1, f);
    fclose(f);
    while (n && (g_token[n - 1] == '\n' || g_token[n - 1] == '\r' || g_token[n - 1] == ' ' || g_token[n - 1] == '\t')) n--;
    g_token[n] = 0;
    return is_hex_string(g_token, n) ? 0 : -2;
}

static int secure_equal(const char *a, const char *b, size_t n) {
    unsigned char diff = 0;
    size_t i;
    for (i = 0; i < n; ++i) diff |= (unsigned char)a[i] ^ (unsigned char)b[i];
    return diff == 0;
}

static int is_private_peer(const OrbisNetSockaddr *peer) {
    uint32_t ip;
    memcpy(&ip, peer->sa_data + 2, sizeof(ip));
    ip = sceNetNtohl(ip);
    return ((ip >> 24) == 10) ||
           ((ip >> 20) == 0xAC1) ||
           ((ip >> 16) == 0xC0A8);
}

static int has_auth(const char *request) {
    const char *p = request;
    const char *needle = "Authorization: Bearer ";
    const size_t prefix_len = sizeof("Authorization: Bearer ") - 1;
    size_t token_len = strlen(g_token);
    while ((p = strstr(p, needle)) != NULL) {
        const char *value = p + prefix_len;
        size_t value_len = strcspn(value, "\r\n");
        if (value_len == token_len && secure_equal(value, g_token, token_len)) return 1;
        p += prefix_len;
    }
    return 0;
}

static void send_all(OrbisNetId fd, const char *data) {
    size_t left = strlen(data);
    while (left && g_running) {
        int sent = sceNetSend(fd, data, left, 0);
        if (sent <= 0) break;
        data += sent;
        left -= (size_t)sent;
    }
}

static void reply(OrbisNetId fd, int code, const char *reason, const char *body) {
    char header[512];
    int n = snprintf(header, sizeof(header),
        "HTTP/1.1 %d %s\r\n"
        "Content-Type: application/json; charset=utf-8\r\n"
        "Content-Length: %u\r\n"
        "Cache-Control: no-store\r\n"
        "Access-Control-Allow-Origin: *\r\n"
        "Access-Control-Allow-Headers: Authorization, Content-Type\r\n"
        "Access-Control-Allow-Methods: GET, OPTIONS\r\n"
        "Connection: close\r\n\r\n",
        code, reason, (unsigned)strlen(body));
    if (n > 0 && (size_t)n < sizeof(header)) {
        send_all(fd, header);
        send_all(fd, body);
    }
}

static void handle_client(OrbisNetId fd, const OrbisNetSockaddr *peer) {
    char request[REQUEST_MAX];
    size_t used = 0;
    int received;
    const char *body;
    if (!is_private_peer(peer)) {
        reply(fd, 403, "Forbidden", "{\"error\":\"private LAN clients only\"}");
        return;
    }
    memset(request, 0, sizeof(request));
    while (used < sizeof(request) - 1 && g_running) {
        received = sceNetRecv(fd, request + used, sizeof(request) - 1 - used, 0);
        if (received <= 0) return;
        used += (size_t)received;
        request[used] = 0;
        if (strstr(request, "\r\n\r\n")) break;
    }
    if (!strstr(request, "\r\n\r\n")) {
        reply(fd, 400, "Bad Request", "{\"error\":\"incomplete request\"}");
        return;
    }
    if (startsWith(request, "OPTIONS ")) {
        reply(fd, 204, "No Content", "");
        return;
    }
    if (!startsWith(request, "GET ")) {
        reply(fd, 405, "Method Not Allowed", "{\"error\":\"GET only\"}");
        return;
    }
    if (!has_auth(request)) {
        reply(fd, 401, "Unauthorized", "{\"error\":\"valid bearer token required\"}");
        return;
    }
    if (startsWith(request, "GET /health ")) {
        body = "{\"ok\":true,\"service\":\"SALAYTA NEXUS\"}";
        reply(fd, 200, "OK", body);
    } else if (startsWith(request, "GET /api/v1/status ")) {
        body = "{\"service\":\"SALAYTA NEXUS\",\"plugin\":\"running\",\"version\":\"2.00\",\"mode\":\"read-only\",\"game_integration\":\"not_implemented\"}";
        reply(fd, 200, "OK", body);
    } else {
        reply(fd, 404, "Not Found", "{\"error\":\"endpoint not found\"}");
    }
}

static void *nexus_server_thread(void *arg) {
    OrbisNetSockaddr address;
    (void)arg;
    memset(&address, 0, sizeof(address));
    address.len = sizeof(address);
    address.sa_family = ORBIS_NET_AF_INET;
    {
        uint16_t port = sceNetHtons(NEXUS_PORT);
        memcpy(address.sa_data, &port, sizeof(port));
    }
    memset(address.sa_data + 2, 0, 4); /* INADDR_ANY */

    g_server_socket = sceNetSocket("SALAYTA_NEXUS", ORBIS_NET_AF_INET, ORBIS_NET_SOCK_STREAM, 0);
    if (g_server_socket < 0) {
        final_printf("[SALAYTA NEXUS] sceNetSocket failed: 0x%08x\n", g_server_socket);
        NotifyStatic(TEX_ICON_SYSTEM, "NEXUS network socket failed");
        return NULL;
    }
    if (sceNetBind(g_server_socket, &address, sizeof(address)) < 0 ||
        sceNetListen(g_server_socket, 2) < 0) {
        final_printf("[SALAYTA NEXUS] bind/listen failed\n");
        NotifyStatic(TEX_ICON_SYSTEM, "NEXUS network bind failed");
        sceNetSocketClose(g_server_socket);
        g_server_socket = -1;
        return NULL;
    }
    final_printf("[SALAYTA NEXUS] Read-only API listening on port %d\n", NEXUS_PORT);
    NotifyStatic(TEX_ICON_SYSTEM, "NEXUS read-only API is ready");
    while (g_running) {
        OrbisNetSockaddr peer;
        OrbisNetSocklen_t peer_len = sizeof(peer);
        OrbisNetId client;
        memset(&peer, 0, sizeof(peer));
        client = sceNetAccept(g_server_socket, &peer, &peer_len);
        if (client < 0) {
            if (g_running) final_printf("[SALAYTA NEXUS] accept failed: 0x%08x\n", client);
            break;
        }
        g_client_socket = client;
        handle_client(client, &peer);
        sceNetSocketClose(client);
        g_client_socket = -1;
    }
    if (g_server_socket >= 0) {
        sceNetSocketClose(g_server_socket);
        g_server_socket = -1;
    }
    final_printf("[SALAYTA NEXUS] Network thread stopped\n");
    return NULL;
}

int32_t attr_public plugin_load(int32_t argc, const char* argv[]) {
    (void)argc;
    (void)argv;
    final_printf("[SALAYTA NEXUS] Native read-only core loaded.\n");
    NotifyStatic(TEX_ICON_SYSTEM, "SALAYTA NEXUS core loaded");
    if (load_pairing_token() != 0) {
        final_printf("[SALAYTA NEXUS] Pairing token missing/invalid: %s\n", TOKEN_PATH);
        NotifyStatic(TEX_ICON_SYSTEM, "NEXUS needs a 32-64 character hex pairing token");
        return 0;
    }
    /* The system may already have initialized SceNet; pool creation is the
       definitive check, so do not fail solely on sceNetInit's return value. */
    (void)sceNetInit();
    g_net_pool = sceNetPoolCreate("SALAYTA_NEXUS", 256 * 1024, 0);
    if (g_net_pool < 0) {
        final_printf("[SALAYTA NEXUS] sceNetPoolCreate failed: 0x%08x\n", g_net_pool);
        NotifyStatic(TEX_ICON_SYSTEM, "NEXUS network pool failed");
        return 0;
    }
    g_running = 1;
    if (scePthreadCreate(&g_server_thread, NULL, nexus_server_thread, NULL, "nexus_http") != 0) {
        g_running = 0;
        final_printf("[SALAYTA NEXUS] server thread creation failed\n");
        NotifyStatic(TEX_ICON_SYSTEM, "NEXUS server thread failed");
    } else {
        g_thread_started = 1;
    }
    return 0;
}

int32_t attr_public plugin_unload(int32_t argc, const char* argv[]) {
    (void)argc;
    (void)argv;
    g_running = 0;
    if (g_client_socket >= 0) sceNetSocketAbort(g_client_socket, 0);
    if (g_server_socket >= 0) sceNetSocketAbort(g_server_socket, 0);
    if (g_thread_started) {
        scePthreadJoin(g_server_thread, NULL);
        g_thread_started = 0;
    }
    if (g_net_pool >= 0) {
        sceNetPoolDestroy(g_net_pool);
        g_net_pool = -1;
    }
    final_printf("[SALAYTA NEXUS] Native core unload requested.\n");
    return 0;
}

s32 attr_module_hidden module_start(s64 argc, const void *args) {
    (void)argc;
    (void)args;
    return 0;
}

s32 attr_module_hidden module_stop(s64 argc, const void *args) {
    (void)argc;
    (void)args;
    return 0;
}
