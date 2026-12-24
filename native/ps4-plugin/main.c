#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include "plugin_common.h"

/*
 * SALAYTA NEXUS safe recovery baseline.
 * Deliberately contains no network calls, worker threads, sockets,
 * filesystem access, hooks, memory access, or game modification.
 * Restore the already device-tested lifecycle-only behavior while the
 * network implementation is redesigned and tested separately.
 */

attr_public const char *g_pluginName = "salayta_nexus";
attr_public const char *g_pluginDesc = "SALAYTA NEXUS Safe Bootstrap";
attr_public const char *g_pluginAuth = "SALAYTA";
attr_public uint32_t g_pluginVersion = 0x00000101; /* 1.01 */

int32_t attr_public plugin_load(int32_t argc, const char* argv[]) {
    (void)argc;
    (void)argv;
    final_printf("[SALAYTA NEXUS] Safe bootstrap started. Network service disabled.\\n");
    NotifyStatic(TEX_ICON_SYSTEM, "SALAYTA NEXUS safe bootstrap loaded");
    return 0;
}

int32_t attr_public plugin_unload(int32_t argc, const char* argv[]) {
    (void)argc;
    (void)argv;
    final_printf("[SALAYTA NEXUS] Safe bootstrap unloaded.\\n");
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
