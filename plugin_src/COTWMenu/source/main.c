#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "plugin_common.h"
#include <Common.h>

attr_public const char *g_pluginName = "COTWMenu";
attr_public const char *g_pluginDesc = "theHunter: Call of the Wild menu framework";
attr_public const char *g_pluginAuth = "COTWMenu project";
attr_public uint32_t g_pluginVersion = 0x00000100;

static struct proc_info g_procInfo;

int32_t attr_public plugin_load(int32_t argc, const char *argv[]) {
    if (sys_sdk_proc_info(&g_procInfo) != 0) {
        final_printf("[COTWMenu] Could not read process information; refusing to initialize.\n");
        return -1;
    }

    if (strcmp(g_procInfo.titleid, "CUSA08661") != 0) {
        final_printf("[COTWMenu] Unsupported title ID: %s\n", g_procInfo.titleid);
        return -1;
    }

    final_printf("[COTWMenu] Loaded for %s version %s at 0x%lx\n",
        g_procInfo.titleid, g_procInfo.version, g_procInfo.base_address);
    Notify(TEX_ICON_SYSTEM, "COTWMenu framework loaded - game build verified before patches");
    return 0;
}

int32_t attr_public plugin_unload(int32_t argc, const char *argv[]) {
    final_printf("[COTWMenu] Unloaded.\n");
    return 0;
}

s32 attr_module_hidden module_start(s64 argc, const void *args) {
    return 0;
}

s32 attr_module_hidden module_stop(s64 argc, const void *args) {
    return 0;
}
