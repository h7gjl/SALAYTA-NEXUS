#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include "plugin_common.h"

/*
 * SALAYTA NEXUS bootstrap plugin.
 * Milestone 0 only: lifecycle proof (load/unload logging + notification).
 * No hooks, memory access, networking, filesystem writes, or game modification.
 */

attr_public const char *g_pluginName = "salayta_nexus";
attr_public const char *g_pluginDesc = "SALAYTA NEXUS Core Bootstrap";
attr_public const char *g_pluginAuth = "SALAYTA";
attr_public uint32_t g_pluginVersion = 0x00000100; /* 1.00 */

int32_t attr_public plugin_load(int32_t argc, const char* argv[]) {
    (void)argc;
    (void)argv;
    final_printf("[SALAYTA NEXUS] Bootstrap plugin started.\n");
    final_printf("[SALAYTA NEXUS] Milestone 0: lifecycle verification only.\n");
    NotifyStatic(TEX_ICON_SYSTEM, "SALAYTA NEXUS bootstrap loaded");
    return 0;
}

int32_t attr_public plugin_unload(int32_t argc, const char* argv[]) {
    (void)argc;
    (void)argv;
    final_printf("[SALAYTA NEXUS] Bootstrap plugin unloaded.\n");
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
