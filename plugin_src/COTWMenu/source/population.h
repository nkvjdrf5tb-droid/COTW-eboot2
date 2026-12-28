#ifndef COTW_POPULATION_H
#define COTW_POPULATION_H

#include <stdint.h>

#define POPULATION_PATCH_RARE 1u
#define POPULATION_PATCH_GREAT_ONES 2u

typedef struct {
    uint32_t items_added;
    uint32_t items_unlocked;
    uint32_t items_topped_up;
    uint32_t weapon_records_added;
    uint32_t already_owned;
    uint32_t files_patched;
} EquipmentPatchStats;

typedef struct {
    uint32_t files_seen;
    uint32_t files_patched;
    uint32_t files_skipped;
    uint32_t great_ones_created;
    uint32_t rare_furs_created;
    uint32_t animals_seen;
} PopulationPatchStats;

int population_patch_all(uint32_t mode, PopulationPatchStats *stats);
int population_restore_all(PopulationPatchStats *stats);
int profile_give_all_weapons(EquipmentPatchStats *stats);
int profile_give_all_ammo(EquipmentPatchStats *stats);

#endif
