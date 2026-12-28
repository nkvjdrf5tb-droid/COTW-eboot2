#ifndef COTW_POPULATION_H
#define COTW_POPULATION_H

#include <stdint.h>

#define POPULATION_PATCH_RARE 1u
#define POPULATION_PATCH_GREAT_ONES 2u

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

#endif
