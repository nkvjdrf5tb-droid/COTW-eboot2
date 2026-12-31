#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include "plugin_common.h"
#include "Common.h"
#include <Patcher.h>
#include "pad.h"
#include "population.h"
#include "overlay.h"

attr_public const char *g_pluginName = "COTWMenu";
attr_public const char *g_pluginDesc = "theHunter: Call of the Wild mod menu";
attr_public const char *g_pluginAuth = "COTWMenu project";
attr_public uint32_t g_pluginVersion = 0x00000100;

HOOK_INIT(scePadRead);
HOOK_INIT(scePadReadState);

static Patcher *g_readExtPatcher;
static Patcher *g_readStateExtPatcher;
static struct proc_info g_procInfo;

#define COTW_GLOBAL_PTR_OFFSET 0x2efbb50ULL
#define COTW_PLAYER_INFO_VTABLE_OFFSET 0x2b182f8ULL
#define COTW_PLAYER_INFO_OFFSET 0x368ULL
#define COTW_PLAYER_READY_OFFSET 0xec10ULL
#define COTW_MONEY_OFFSET 0xa0ULL       /* m_Money / m_CashAvailable at global + 0x408 */
#define COTW_SKILL_POINTS_OFFSET 0x14ULL /* m_SkillPoints at global + 0x37c */
#define COTW_PERK_POINTS_OFFSET 0x18ULL  /* m_PerkPoints at global + 0x380 */
#define COTW_EXPERIENCE_OFFSET 0x10ULL  /* m_Experience at global + 0x378 */
#define COTW_LEVEL_OFFSET 0x0cULL       /* m_Level at global + 0x374 */
#define MAX_LEVEL_VALUE 60U

#define BUTTON_MENU_COMBO (SCE_PAD_BUTTON_R1 | SCE_PAD_BUTTON_SQUARE)
#define MAX_MONEY_VALUE 9999999U
#define MAX_SKILL_VALUE 22U
#define MAX_PERK_VALUE 22U
#define MAX_EXPERIENCE_VALUE 293384U

typedef struct {
    uint64_t info_address;
    uint32_t money;
    uint32_t skill_points;
    uint32_t perk_points;
    uint32_t experience;
    uint32_t level;
} PlayerStats;

static bool g_menuOpen = false;
static int g_menuIndex = 0;
static char g_menuStatus[192] = "READY  /  SELECT AN OPTION";

static void set_menu_status(const char *message) {
    if (!message) message = "";
    snprintf(g_menuStatus, sizeof(g_menuStatus), "%s", message);
}
static uint32_t g_previousButtons = 0;
static uint32_t g_lastLoggedButtons = 0xffffffffU;
static bool g_readHookFirstLogged = false;
static bool g_readStateHookFirstLogged = false;
static void draw_menu_overlay(uint32_t *fb, uint32_t pitch, uint32_t width, uint32_t height);

static const char *g_menuItems[] = {
    "Max Money",
    "Max Skill Points",
    "Max Perk Points",
    "Max Experience",
    "Max Level",
    "Great Ones + Rare Furs (All Reserves)",
    "Give All Weapons",
    "Give All Ammo",
    "Restore All Save Backups",
    "Show Player Stats",
    "Close Menu"
};

static bool proc_read(uint64_t address, void *data, uint64_t length) {
    if (!address || !data || !length) return false;
    struct proc_rw rw;
    memset(&rw, 0, sizeof(rw));
    rw.address = address;
    rw.data = data;
    rw.length = length;
    rw.write_flags = 0;
    return sys_sdk_proc_rw(&rw) == 0;
}

static bool proc_write(uint64_t address, const void *data, uint64_t length) {
    if (!address || !data || !length) return false;
    struct proc_rw rw;
    memset(&rw, 0, sizeof(rw));
    rw.address = address;
    rw.data = (void *)data;
    rw.length = length;
    rw.write_flags = 1;
    return sys_sdk_proc_rw(&rw) == 0;
}

static bool get_player_stats(PlayerStats *stats) {
    if (!stats || !g_procInfo.base_address) return false;

    uint64_t game_object = 0;
    if (!proc_read(g_procInfo.base_address + COTW_GLOBAL_PTR_OFFSET,
                   &game_object, sizeof(game_object))) return false;

    if (game_object < 0x100000ULL || game_object >= 0x800000000000ULL) return false;

    uint64_t vtable = 0;
    if (!proc_read(game_object, &vtable, sizeof(vtable))) return false;
    if (vtable != g_procInfo.base_address + COTW_PLAYER_INFO_VTABLE_OFFSET) return false;

    uint8_t ready = 0;
    if (!proc_read(game_object + COTW_PLAYER_READY_OFFSET, &ready, sizeof(ready)) || !ready) {
        return false;
    }

    uint64_t info = game_object + COTW_PLAYER_INFO_OFFSET;
    PlayerStats current;
    memset(&current, 0, sizeof(current));
    current.info_address = info;

    if (!proc_read(info + COTW_MONEY_OFFSET, &current.money, sizeof(current.money))) return false;
    if (!proc_read(info + COTW_SKILL_POINTS_OFFSET, &current.skill_points, sizeof(current.skill_points))) return false;
    if (!proc_read(info + COTW_PERK_POINTS_OFFSET, &current.perk_points, sizeof(current.perk_points))) return false;
    if (!proc_read(info + COTW_EXPERIENCE_OFFSET, &current.experience, sizeof(current.experience))) return false;
    if (!proc_read(info + COTW_LEVEL_OFFSET, &current.level, sizeof(current.level))) return false;

    if (current.money > 1000000000U ||
        current.skill_points > 1000000U ||
        current.perk_points > 1000000U ||
        current.experience > 2000000000U || current.level > 1000U) return false;

    *stats = current;
    return true;
}

static bool save_file_edits_allowed(void) {
    if (!g_procInfo.base_address) {
        set_menu_status("SAVE EDIT BLOCKED: GAME STATE UNAVAILABLE");
        return false;
    }

    uint64_t game_object = 0;
    if (!proc_read(g_procInfo.base_address + COTW_GLOBAL_PTR_OFFSET,
                   &game_object, sizeof(game_object)) ||
        game_object < 0x100000ULL || game_object >= 0x800000000000ULL) {
        set_menu_status("SAVE EDIT BLOCKED: GAME STATE UNAVAILABLE");
        return false;
    }

    uint64_t vtable = 0;
    uint8_t ready = 1;
    if (!proc_read(game_object, &vtable, sizeof(vtable)) ||
        vtable != g_procInfo.base_address + COTW_PLAYER_INFO_VTABLE_OFFSET ||
        !proc_read(game_object + COTW_PLAYER_READY_OFFSET, &ready, sizeof(ready))) {
        set_menu_status("SAVE EDIT BLOCKED: GAME STATE UNAVAILABLE");
        return false;
    }

    if (ready != 0) {
        set_menu_status("GO TO MAIN MENU BEFORE EDITING SAVES");
        return false;
    }
    return true;
}

static void show_stats(void) {
    PlayerStats s;
    if (!get_player_stats(&s)) {
        set_menu_status("PLAYER DATA NOT READY - LOAD INTO A RESERVE");
        return;
    }
    snprintf(g_menuStatus, sizeof(g_menuStatus),
             "PLAYER STATS  LVL %u  |  MONEY %u  |  SKILL %u  |  PERK %u  |  XP %u",
             s.level, s.money, s.skill_points, s.perk_points, s.experience);
}

static void show_menu(void) {
}

static bool g_firstMenuDrawLogged = false;

static void draw_menu_overlay(uint32_t *fb, uint32_t pitch, uint32_t width, uint32_t height) {
    if (!g_menuOpen || !fb || width < 800 || height < 600) return;
    if (!g_firstMenuDrawLogged) {
        final_printf("[COTWMenu] First menu frame draw: %ux%u pitch=%u\\n",
            width, height, pitch);
        g_firstMenuDrawLogged = true;
    }
    const int panelW = (int)width - 120, panelH = (int)height - 80;
    const int x = 60, y = 40;
    const uint32_t panel = OVERLAY_COLOR(13, 22, 28), border = OVERLAY_COLOR(178, 126, 55);
    const uint32_t white = OVERLAY_COLOR(238, 238, 232), muted = OVERLAY_COLOR(160, 174, 174);
    const uint32_t selected = OVERLAY_COLOR(53, 83, 91), accent = OVERLAY_COLOR(221, 170, 84);
    static PlayerStats cached_stats;
    static bool cached_stats_valid = false;
    static uint64_t last_stats_refresh_us = 0;
    uint64_t now_us = sceKernelGetProcessTime();
    if (!cached_stats_valid || now_us - last_stats_refresh_us >= 500000) {
        cached_stats_valid = get_player_stats(&cached_stats);
        last_stats_refresh_us = now_us;
    }
    overlay_draw_rect(fb, pitch, x, y, panelW, panelH, panel);
    overlay_draw_rect(fb, pitch, x, y, panelW, 6, border);
    overlay_draw_rect(fb, pitch, x, y + panelH - 5, panelW, 5, border);
    overlay_draw_text_2x(fb, pitch, x + 42, y + 28, "COTW MENU  /  VERSION 2.11", accent, panel);
    overlay_draw_text_2x(fb, pitch, x + 42, y + 62, "THE HUNTER: CALL OF THE WILD", muted, panel);
    overlay_draw_rect(fb, pitch, x + 38, y + 100, panelW - 76, 3, border);
    char statsLine[160];
    if (cached_stats_valid) snprintf(statsLine, sizeof(statsLine),
        "LEVEL: %u     MONEY: %u     SKILL: %u     PERK: %u     XP: %u",
        cached_stats.level, cached_stats.money, cached_stats.skill_points,
        cached_stats.perk_points, cached_stats.experience);
    else snprintf(statsLine, sizeof(statsLine), "PLAYER DATA: WAITING FOR GAME");
    overlay_draw_text_2x(fb, pitch, x + 42, y + 120, statsLine, white, panel);
    overlay_draw_rect(fb, pitch, x + 38, y + 158, panelW - 76, 2, border);
    int count = (int)(sizeof(g_menuItems) / sizeof(g_menuItems[0]));
    const int rowStart = y + 178, rowStep = 54;
    for (int i = 0; i < count; i++) {
        int rowY = rowStart + i * rowStep;
        uint32_t rowBg = (i == g_menuIndex) ? selected : panel;
        if (i == g_menuIndex) {
            overlay_draw_rect(fb, pitch, x + 32, rowY - 7, panelW - 64, 44, selected);
            overlay_draw_rect(fb, pitch, x + 32, rowY - 7, 6, 44, accent);
        }
        overlay_draw_text_2x(fb, pitch, x + 54, rowY, (i == g_menuIndex) ? ">" : " ", accent, rowBg);
        overlay_draw_text_2x(fb, pitch, x + 94, rowY, g_menuItems[i],
                             (i == g_menuIndex) ? white : muted, rowBg);
    }
    overlay_draw_rect(fb, pitch, x + 38, y + panelH - 92, panelW - 76, 2, border);
    char statusLine[80];
    snprintf(statusLine, sizeof(statusLine), "%.70s", g_menuStatus);
    overlay_draw_text_2x(fb, pitch, x + 42, y + panelH - 78, statusLine, white, panel);
    overlay_draw_text_2x(fb, pitch, x + 42, y + panelH - 42,
        "UP/DOWN: SELECT     X: ACTIVATE     CIRCLE: CLOSE     R1+SQUARE: TOGGLE", muted, panel);
}

static void apply_menu_item(void) {
    if (g_menuIndex == 5) {
        if (!save_file_edits_allowed()) return;
        PopulationPatchStats population;
        if (population_patch_all(POPULATION_PATCH_RARE | POPULATION_PATCH_GREAT_ONES,
                                 &population)) {
            snprintf(g_menuStatus, sizeof(g_menuStatus),
                     "POPULATION UPDATED: %u FILES / %u GREAT ONES / %u RARES",
                     population.files_patched, population.great_ones_created,
                     population.rare_furs_created);
        } else if (population.files_seen == 0) {
            set_menu_status("NO POPULATION FILES FOUND - USE MAIN MENU");
        } else {
            snprintf(g_menuStatus, sizeof(g_menuStatus),
                     "NO COMPATIBLE FILES CHANGED - SKIPPED %u",
                     population.files_skipped);
        }
        return;
    }

    if (g_menuIndex == 6) {
        if (!save_file_edits_allowed()) return;
        EquipmentPatchStats equipment;
        if (profile_give_all_weapons(&equipment)) {
            snprintf(g_menuStatus, sizeof(g_menuStatus),
                     "WEAPONS: +%u / UNLOCKED %u / TOPPED UP %u - RESTART GAME",
                     equipment.items_added, equipment.items_unlocked,
                     equipment.items_topped_up);
        } else if (equipment.already_owned > 0) {
            snprintf(g_menuStatus, sizeof(g_menuStatus),
                     "WEAPONS ALREADY OWNED: %u", equipment.already_owned);
        } else {
            set_menu_status("WEAPON EDIT FAILED - PROFILE NOT FOUND/UNSUPPORTED");
        }
        return;
    }

    if (g_menuIndex == 7) {
        if (!save_file_edits_allowed()) return;
        EquipmentPatchStats equipment;
        if (profile_give_all_ammo(&equipment)) {
            snprintf(g_menuStatus, sizeof(g_menuStatus),
                     "AMMO: +%u / UNLOCKED %u / TOPPED UP %u - RESTART GAME",
                     equipment.items_added, equipment.items_unlocked,
                     equipment.items_topped_up);
        } else if (equipment.already_owned > 0) {
            snprintf(g_menuStatus, sizeof(g_menuStatus),
                     "AMMO ALREADY OWNED: %u", equipment.already_owned);
        } else {
            set_menu_status("AMMO EDIT FAILED - PROFILE NOT FOUND/UNSUPPORTED");
        }
        return;
    }

    if (g_menuIndex == 8) {
        if (!save_file_edits_allowed()) return;
        PopulationPatchStats population;
        if (population_restore_all(&population)) {
            snprintf(g_menuStatus, sizeof(g_menuStatus),
                     "RESTORED %u SAVE FILES FROM BACKUP", population.files_patched);
        } else {
            set_menu_status("NO SAVE BACKUPS FOUND");
        }
        return;
    }

    if (g_menuIndex == 9) {
        show_stats();
        return;
    }
    if (g_menuIndex == 10) {
        g_menuOpen = false;
        set_menu_status("MENU CLOSED");
        return;
    }

    PlayerStats s;
    if (!get_player_stats(&s)) {
        set_menu_status("PLAYER DATA NOT READY - LOAD INTO A RESERVE");
        return;
    }

    uint32_t value = 0;
    uint64_t address = 0;
    const char *label = g_menuItems[g_menuIndex];

    switch (g_menuIndex) {
        case 0: value = MAX_MONEY_VALUE; address = s.info_address + COTW_MONEY_OFFSET; break;
        case 1: value = MAX_SKILL_VALUE; address = s.info_address + COTW_SKILL_POINTS_OFFSET; break;
        case 2: value = MAX_PERK_VALUE; address = s.info_address + COTW_PERK_POINTS_OFFSET; break;
        case 3: value = MAX_EXPERIENCE_VALUE; address = s.info_address + COTW_EXPERIENCE_OFFSET; break;
        case 4: value = MAX_LEVEL_VALUE; address = s.info_address + COTW_LEVEL_OFFSET; break;
        default: return;
    }

    if (!proc_write(address, &value, sizeof(value))) {
        snprintf(g_menuStatus, sizeof(g_menuStatus), "COULD NOT WRITE %s", label);
        return;
    }

    PlayerStats after;
    if (get_player_stats(&after)) {
        snprintf(g_menuStatus, sizeof(g_menuStatus),
                 "%s APPLIED  |  LVL %u  MONEY %u  SKILL %u  PERK %u  XP %u",
                 label, after.level, after.money, after.skill_points,
                 after.perk_points, after.experience);
    } else {
        snprintf(g_menuStatus, sizeof(g_menuStatus), "%s APPLIED", label);
    }
}

static void process_pad_buttons(uint32_t buttons) {
    bool openPressed = ((buttons & BUTTON_MENU_COMBO) == BUTTON_MENU_COMBO) &&
                       ((g_previousButtons & BUTTON_MENU_COMBO) != BUTTON_MENU_COMBO);

    if (openPressed) {
        g_menuOpen = !g_menuOpen;
        g_menuIndex = 0;
        overlay_request_redraw();
        if (g_menuOpen) {
            show_menu();
            if (!overlay_is_active())
                set_menu_status("OVERLAY NOT ACTIVE - CHECK VIDEO HOOKS");
        }
    } else if (g_menuOpen) {
        if ((buttons & SCE_PAD_BUTTON_UP) && !(g_previousButtons & SCE_PAD_BUTTON_UP)) {
            g_menuIndex--;
            overlay_request_redraw();
            if (g_menuIndex < 0) g_menuIndex = (int)(sizeof(g_menuItems) / sizeof(g_menuItems[0])) - 1;
            show_menu();
        } else if ((buttons & SCE_PAD_BUTTON_DOWN) && !(g_previousButtons & SCE_PAD_BUTTON_DOWN)) {
            g_menuIndex++;
            overlay_request_redraw();
            if (g_menuIndex >= (int)(sizeof(g_menuItems) / sizeof(g_menuItems[0]))) g_menuIndex = 0;
            show_menu();
        } else if ((buttons & SCE_PAD_BUTTON_CROSS) && !(g_previousButtons & SCE_PAD_BUTTON_CROSS)) {
            apply_menu_item();
            if (g_menuOpen) show_menu();
        } else if ((buttons & SCE_PAD_BUTTON_CIRCLE) && !(g_previousButtons & SCE_PAD_BUTTON_CIRCLE)) {
            g_menuOpen = false;
            overlay_request_redraw();
        }
    }

    g_previousButtons = buttons;
}

int32_t scePadRead_hook(int32_t handle, ScePadData *data, int32_t num) {
    int32_t ret = scePadReadExt(handle, data, num);
    if (!g_readHookFirstLogged) {
        final_printf("[COTWMenu][INPUT] scePadRead hook entered handle=%d num=%d ret=%d data=%p\\n",
                     handle, num, ret, data);
        g_readHookFirstLogged = true;
    }
    if (ret > 0 && data) {
        for (int i = 0; i < ret; i++) {
            uint32_t buttons = data[i].buttons;
            if (buttons != g_lastLoggedButtons) {
                final_printf("[COTWMenu][INPUT] scePadRead buttons=0x%08x connected=%u\\n",
                             buttons, data[i].connected ? 1U : 0U);
                g_lastLoggedButtons = buttons;
            }
            process_pad_buttons(buttons);
        }
    }
    overlay_poll_draw();
    return ret;
}

int32_t scePadReadState_hook(int32_t handle, ScePadData *data) {
    int32_t ret = scePadReadStateExt(handle, data);
    if (!g_readStateHookFirstLogged) {
        final_printf("[COTWMenu][INPUT] scePadReadState hook entered handle=%d ret=%d data=%p\\n",
                     handle, ret, data);
        g_readStateHookFirstLogged = true;
    }
    if (ret != 0 || !data) return ret;
    if (data->buttons != g_lastLoggedButtons) {
        final_printf("[COTWMenu][INPUT] scePadReadState buttons=0x%08x connected=%u\\n",
                     data->buttons, data->connected ? 1U : 0U);
        g_lastLoggedButtons = data->buttons;
    }
    process_pad_buttons(data->buttons);
    overlay_poll_draw();
    return ret;
}

s32 attr_public plugin_load(s32 argc, const char *argv[]) {
    final_printf("[COTWMenu] Loading plugin.\n");

    if (sys_sdk_proc_info(&g_procInfo) != 0) {
        final_printf("[COTWMenu] Could not read process information.\n");
        return -1;
    }

    if (strcmp(g_procInfo.titleid, "CUSA08661") != 0) {
        final_printf("[COTWMenu] Unsupported title ID: %s\n", g_procInfo.titleid);
        return -1;
    }

    if (strncmp(g_procInfo.version, "02.11", 5) != 0 &&
        strncmp(g_procInfo.version, "2.11", 4) != 0) {
        final_printf("[COTWMenu] Unsupported game version: %s\n", g_procInfo.version);
        return -1;
    }

    char module[256];
    snprintf(module, sizeof(module), "/%s/common/lib/%s",
             sceKernelGetFsSandboxRandomWord(), "libScePad.sprx");
    int handle = 0;
    sys_dynlib_load_prx(module, &handle);

    g_readExtPatcher = (Patcher *)malloc(sizeof(Patcher));
    g_readStateExtPatcher = (Patcher *)malloc(sizeof(Patcher));
    if (!g_readExtPatcher || !g_readStateExtPatcher) {
        free(g_readExtPatcher);
        free(g_readStateExtPatcher);
        g_readExtPatcher = NULL;
        g_readStateExtPatcher = NULL;
        return -1;
    }

    Patcher_Construct(g_readExtPatcher);
    Patcher_Construct(g_readStateExtPatcher);

    uint8_t patchRead[5] = {0x31, 0xC9, 0x90, 0x90, 0x90};
    uint8_t patchReadState[5] = {0x31, 0xD2, 0x90, 0x90, 0x90};
    Patcher_Install_Patch(g_readExtPatcher, (uint64_t)scePadReadExt, patchRead, sizeof(patchRead));
    Patcher_Install_Patch(g_readStateExtPatcher, (uint64_t)scePadReadStateExt, patchReadState, sizeof(patchReadState));

    HOOK32(scePadRead);
    HOOK32(scePadReadState);
    final_printf("[COTWMenu][INPUT] hook setup read fn=%p stub=%p trampoline=%p; state fn=%p stub=%p trampoline=%p\\n",
        (void *)Detour_scePadRead.FunctionPtr, Detour_scePadRead.StubPtr,
        Detour_scePadRead.TrampolinePtr, (void *)Detour_scePadReadState.FunctionPtr,
        Detour_scePadReadState.StubPtr, Detour_scePadReadState.TrampolinePtr);
    final_printf("[COTWMenu][INPUT] ext read=%p ext state=%p\\n",
        (void *)scePadReadExt, (void *)scePadReadStateExt);

    /* Register the full-screen renderer before installing VideoOut hooks. */
    overlay_set_draw_callback(draw_menu_overlay);
    if (overlay_init() != 0) {
        final_printf("[COTWMenu] WARNING: full-screen overlay initialization failed.\\n");
    } else {
        final_printf("[COTWMenu] Full-screen overlay initialization requested.\\n");
    }

    PlayerStats stats;
    if (get_player_stats(&stats))
        set_menu_status("READY  /  PRESS R1 + SQUARE TO OPEN");
    else
        set_menu_status("LOADED  /  WAITING FOR PLAYER DATA");
    final_printf("[COTWMenu] Loaded. Press R1 + Square to open.\\n");

    return 0;
}

s32 attr_public plugin_unload(s32 argc, const char *argv[]) {
    g_menuOpen = false;
    overlay_set_draw_callback(NULL);
    overlay_cleanup();

    UNHOOK(scePadRead);
    UNHOOK(scePadReadState);

    if (g_readExtPatcher) {
        Patcher_Destroy(g_readExtPatcher);
        free(g_readExtPatcher);
        g_readExtPatcher = NULL;
    }
    if (g_readStateExtPatcher) {
        Patcher_Destroy(g_readStateExtPatcher);
        free(g_readStateExtPatcher);
        g_readStateExtPatcher = NULL;
    }

    final_printf("[COTWMenu] Unloaded.\n");
    return 0;
}

s32 attr_module_hidden module_start(s64 argc, const void *args) { return 0; }
s32 attr_module_hidden module_stop(s64 argc, const void *args) { return 0; }
