#include "population.h"
#include "population_meta.h"
#include "weapon_meta.h"

#include <dirent.h>
#include <fcntl.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <time.h>
#include "miniz.h"

#ifndef PATH_MAX
#define PATH_MAX 1024
#endif

#define MAX_POP_FILE_SIZE (8u * 1024u * 1024u)
#define MAX_TYPE_COUNT 4096u
#define MAX_NAME_COUNT 4096u
#define MAX_ARRAY_COUNT 100000u
#define FILE_PREFIX "animal_population_"
#define BACKUP_SUFFIX ".COTWMenu.bak"
#define TEMP_SUFFIX ".COTWMenu.tmp"

typedef struct {
    const char *name;
    uint32_t type_hash;
    uint32_t size;
    uint32_t offset;
} AdfMember;

typedef struct {
    uint32_t meta;
    uint32_t size;
    uint32_t hash;
    uint32_t element_hash;
    uint32_t element_len;
    const char *name;
    uint32_t member_count;
    AdfMember *members;
} AdfType;

typedef struct {
    uint32_t type_hash;
    uint32_t offset;
    uint32_t size;
} AdfInstance;

typedef struct {
    const uint8_t *data;
    size_t size;
    size_t prefix;
    char **names;
    size_t name_count;
    AdfType *types;
    size_t type_count;
    AdfInstance *instances;
    size_t instance_count;
} AdfFile;

typedef struct {
    size_t offset;
    float score;
    int valid;
} AnimalCandidate;

typedef struct {
    uint8_t *plain;
    size_t plain_size;
    int wrapped;
    uint8_t header[32];
} SavePayload;

static uint32_t rd32(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static uint64_t rd64(const uint8_t *p) {
    return (uint64_t)rd32(p) | ((uint64_t)rd32(p + 4) << 32);
}

static void wr32(uint8_t *p, uint32_t value) {
    p[0] = (uint8_t)value;
    p[1] = (uint8_t)(value >> 8);
    p[2] = (uint8_t)(value >> 16);
    p[3] = (uint8_t)(value >> 24);
}

static void wr64(uint8_t *p, uint64_t value) {
    wr32(p, (uint32_t)value);
    wr32(p + 4, (uint32_t)(value >> 32));
}

static int range_ok(size_t total, size_t offset, size_t length) {
    return offset <= total && length <= total - offset;
}

static int read_int_field(const uint8_t *data, size_t size, size_t offset,
                          uint32_t field_size, uint32_t *value) {
    if (!value) return 0;
    if (field_size == 1) {
        if (!range_ok(size, offset, 1)) return 0;
        *value = data[offset];
        return 1;
    }
    if (field_size == 4) {
        if (!range_ok(size, offset, 4)) return 0;
        *value = rd32(data + offset);
        return 1;
    }
    return 0;
}

static int write_int_field(uint8_t *data, size_t size, size_t offset,
                           uint32_t field_size, uint32_t value) {
    if (field_size == 1) {
        if (value > 0xffu || !range_ok(size, offset, 1)) return 0;
        data[offset] = (uint8_t)value;
        return 1;
    }
    if (field_size == 4) {
        if (!range_ok(size, offset, 4)) return 0;
        wr32(data + offset, value);
        return 1;
    }
    return 0;
}

static int read_float_field(const uint8_t *data, size_t size, size_t offset,
                            float *value) {
    uint32_t bits;
    if (!value || !range_ok(size, offset, 4)) return 0;
    bits = rd32(data + offset);
    memcpy(value, &bits, sizeof(bits));
    return isfinite(*value);
}

static int write_float_field(uint8_t *data, size_t size, size_t offset,
                             float value) {
    uint32_t bits;
    if (!isfinite(value) || !range_ok(size, offset, 4)) return 0;
    memcpy(&bits, &value, sizeof(bits));
    wr32(data + offset, bits);
    return 1;
}

static int decode_save_payload(const uint8_t *file, size_t file_size,
                               SavePayload *payload) {
    uint64_t declared_a, declared_b;
    mz_ulong output_size;
    int zresult;

    if (!file || !payload || file_size == 0) return 0;
    memset(payload, 0, sizeof(*payload));

    if (file_size >= 32 && memcmp(file, "SAVE", 4) == 0 &&
        memcmp(file + 16, "COMP", 4) == 0) {
        declared_a = rd64(file + 8);
        declared_b = rd64(file + 24);
        if (declared_a == 0 || declared_a != declared_b ||
            declared_a > MAX_POP_FILE_SIZE) return 0;

        payload->plain = (uint8_t *)malloc(declared_a);
        if (!payload->plain) return 0;
        output_size = (mz_ulong)declared_a;
        zresult = mz_uncompress(payload->plain, &output_size,
                             file + 32, (mz_ulong)(file_size - 32));
        if (zresult != MZ_OK || output_size != declared_a) {
            free(payload->plain);
            memset(payload, 0, sizeof(*payload));
            return 0;
        }
        payload->plain_size = declared_a;
        payload->wrapped = 1;
        memcpy(payload->header, file, 32);
        return 1;
    }

    payload->plain = (uint8_t *)malloc(file_size);
    if (!payload->plain) return 0;
    memcpy(payload->plain, file, file_size);
    payload->plain_size = file_size;
    payload->wrapped = 0;
    return 1;
}

static int encode_save_payload(const SavePayload *payload,
                               uint8_t **output, size_t *output_size) {
    uint8_t *result;
    if (!payload || !payload->plain || !output || !output_size) return 0;

    if (!payload->wrapped) {
        result = (uint8_t *)malloc(payload->plain_size);
        if (!result) return 0;
        memcpy(result, payload->plain, payload->plain_size);
        *output = result;
        *output_size = payload->plain_size;
        return 1;
    }

    if (payload->plain_size > UINT64_MAX) return 0;
    {
        mz_ulong compressed_size = mz_compressBound((mz_ulong)payload->plain_size);
        uint8_t *compressed = (uint8_t *)malloc((size_t)compressed_size);
        if (!compressed) return 0;
        if (mz_compress2(compressed, &compressed_size, payload->plain,
                      (mz_ulong)payload->plain_size, MZ_BEST_SPEED) != MZ_OK) {
            free(compressed);
            return 0;
        }

        result = (uint8_t *)malloc(32u + (size_t)compressed_size);
        if (!result) {
            free(compressed);
            return 0;
        }
        memcpy(result, payload->header, 32);
        wr64(result + 8, (uint64_t)payload->plain_size);
        wr64(result + 24, (uint64_t)payload->plain_size);
        memcpy(result + 32, compressed, (size_t)compressed_size);
        *output = result;
        *output_size = 32u + (size_t)compressed_size;
        free(compressed);
        return 1;
    }
}

static void free_adf(AdfFile *adf) {
    size_t i;
    if (!adf) return;
    if (adf->types) {
        for (i = 0; i < adf->type_count; i++) free(adf->types[i].members);
    }
    if (adf->names) {
        for (i = 0; i < adf->name_count; i++) free(adf->names[i]);
    }
    free(adf->names);
    free(adf->types);
    free(adf->instances);
    memset(adf, 0, sizeof(*adf));
}

static int parse_adf(const uint8_t *file, size_t file_size, AdfFile *adf) {
    const uint8_t *data;
    size_t size, cursor, i;
    uint32_t instance_count, instance_offset, type_count, type_offset;
    uint32_t name_count, name_offset, total_size;

    if (!file || !adf) return 0;
    memset(adf, 0, sizeof(*adf));

    if (file_size >= 9 && memcmp(file, " FDA", 4) == 0) {
        adf->prefix = 0;
    } else if (file_size >= 14 && memcmp(file + 5, " FDA", 4) == 0) {
        adf->prefix = 5;
    } else {
        return 0;
    }

    data = file + adf->prefix;
    size = file_size - adf->prefix;
    if (size < 0x40 || memcmp(data, " FDA", 4) != 0) return 0;

    instance_count = rd32(data + 8);
    instance_offset = rd32(data + 12);
    type_count = rd32(data + 16);
    type_offset = rd32(data + 20);
    name_count = rd32(data + 32);
    name_offset = rd32(data + 36);
    total_size = rd32(data + 40);

    if (!instance_count || instance_count > 64 ||
        !type_count || type_count > MAX_TYPE_COUNT ||
        !name_count || name_count > MAX_NAME_COUNT ||
        total_size < 0x40 || total_size > size ||
        !range_ok(size, name_offset, name_count) ||
        !range_ok(size, instance_offset, (size_t)instance_count * 24u)) {
        return 0;
    }

    adf->data = data;
    adf->size = size;
    adf->name_count = name_count;
    adf->names = (char **)calloc(name_count, sizeof(char *));
    if (!adf->names) goto fail;

    cursor = (size_t)name_offset + name_count;
    for (i = 0; i < name_count; i++) {
        size_t length = data[(size_t)name_offset + i];
        if (!range_ok(size, cursor, length + 1u)) goto fail;
        adf->names[i] = (char *)malloc(length + 1u);
        if (!adf->names[i]) goto fail;
        memcpy(adf->names[i], data + cursor, length);
        adf->names[i][length] = '\0';
        cursor += length + 1u;
    }

    adf->type_count = type_count;
    adf->types = (AdfType *)calloc(type_count, sizeof(AdfType));
    if (!adf->types) goto fail;

    cursor = type_offset;
    for (i = 0; i < type_count; i++) {
        AdfType *type = &adf->types[i];
        uint64_t name_index;
        uint32_t child_count;
        size_t j;

        if (!range_ok(size, cursor, 40u)) goto fail;
        type->meta = rd32(data + cursor);
        type->size = rd32(data + cursor + 4);
        type->hash = rd32(data + cursor + 12);
        name_index = rd64(data + cursor + 16);
        type->element_hash = rd32(data + cursor + 28);
        type->element_len = rd32(data + cursor + 32);
        child_count = rd32(data + cursor + 36);

        if (name_index >= name_count) goto fail;
        type->name = adf->names[(size_t)name_index];
        cursor += 40u;

        if (type->meta == 1u) {
            if (child_count > 4096u ||
                !range_ok(size, cursor, (size_t)child_count * 32u)) goto fail;
            type->member_count = child_count;
            if (child_count) {
                type->members = (AdfMember *)calloc(child_count, sizeof(AdfMember));
                if (!type->members) goto fail;
            }
            for (j = 0; j < child_count; j++) {
                uint64_t member_name;
                uint32_t packed_offset;
                AdfMember *member = &type->members[j];
                member_name = rd64(data + cursor);
                member->type_hash = rd32(data + cursor + 8);
                member->size = rd32(data + cursor + 12);
                packed_offset = rd32(data + cursor + 16);
                if (member_name >= name_count) goto fail;
                member->name = adf->names[(size_t)member_name];
                member->offset = packed_offset & 0x00ffffffu;
                cursor += 32u;
            }
        } else if (type->meta == 7u || type->meta == 8u) {
            size_t extra = (size_t)child_count * 12u;
            if (!range_ok(size, cursor, extra)) goto fail;
            cursor += extra;
        }
    }

    adf->instance_count = instance_count;
    adf->instances = (AdfInstance *)calloc(instance_count, sizeof(AdfInstance));
    if (!adf->instances) goto fail;

    cursor = instance_offset;
    for (i = 0; i < instance_count; i++) {
        uint64_t name_index;
        if (!range_ok(size, cursor, 24u)) goto fail;
        adf->instances[i].type_hash = rd32(data + cursor + 4);
        adf->instances[i].offset = rd32(data + cursor + 8);
        adf->instances[i].size = rd32(data + cursor + 12);
        name_index = rd64(data + cursor + 16);
        if (name_index >= name_count ||
            !range_ok(size, adf->instances[i].offset, adf->instances[i].size)) goto fail;
        cursor += 24u;
    }

    return 1;

fail:
    free_adf(adf);
    return 0;
}

static const AdfType *find_type(const AdfFile *adf, uint32_t hash) {
    size_t i;
    if (!adf) return NULL;
    for (i = 0; i < adf->type_count; i++) {
        if (adf->types[i].hash == hash) return &adf->types[i];
    }
    return NULL;
}

static const AdfMember *find_member(const AdfFile *adf, uint32_t type_hash,
                                    const char *name) {
    const AdfType *type = find_type(adf, type_hash);
    size_t i;
    if (!type || !name) return NULL;
    for (i = 0; i < type->member_count; i++) {
        if (strcmp(type->members[i].name, name) == 0) return &type->members[i];
    }
    return NULL;
}

static int get_array_type(const AdfFile *adf, const AdfMember *member,
                          const AdfType **element_type) {
    const AdfType *array_type;
    if (!member || !element_type) return 0;
    array_type = find_type(adf, member->type_hash);
    if (!array_type || array_type->meta != 3u) return 0;
    *element_type = find_type(adf, array_type->element_hash);
    return *element_type != NULL;
}

static int array_at(const AdfFile *adf, size_t base, size_t field,
                    size_t element_size, size_t *items_at, size_t *count) {
    uint32_t relative;
    uint64_t number;
    size_t target, bytes;
    if (!adf || !items_at || !count ||
        !range_ok(adf->size, field, 16u)) return 0;

    relative = rd32(adf->data + field);
    number = rd64(adf->data + field + 8);
    if (number > MAX_ARRAY_COUNT || relative > adf->size ||
        base > adf->size - relative) return 0;

    target = base + relative;
    if (number && (!element_size || number > SIZE_MAX / element_size)) return 0;
    bytes = (size_t)number * element_size;
    if (!range_ok(adf->size, target, bytes)) return 0;

    *items_at = target;
    *count = (size_t)number;
    return 1;
}

static const COTWReserveMeta *find_reserve(int id) {
    size_t i;
    for (i = 0; i < COTW_RESERVE_COUNT; i++) {
        if (cotw_reserves[i].id == id) return &cotw_reserves[i];
    }
    return NULL;
}

static const COTWSpeciesMeta *find_species_meta(const char *name) {
    size_t i;
    for (i = 0; i < COTW_SPECIES_META_COUNT; i++) {
        if (strcmp(cotw_species_meta[i].name, name) == 0) return &cotw_species_meta[i];
    }
    return NULL;
}

static void candidate_add(AnimalCandidate *best, AnimalCandidate *second,
                          size_t offset, float score) {
    AnimalCandidate candidate;
    candidate.offset = offset;
    candidate.score = score;
    candidate.valid = 1;

    if (!best->valid || score > best->score) {
        *second = *best;
        *best = candidate;
    } else if (!second->valid || score > second->score) {
        *second = candidate;
    }
}

static const char *reserve22_species_from_hash(uint32_t hash) {
    switch (hash) {
        case 0x08d561a7u: return "fallow_deer";
        case 0x16272898u: return "rio_grande_turkey";
        case 0x2d30b3ceu: return "prong_horn";
        case 0x4788fa31u: return "pere_davids_deer";
        case 0x515d01c1u: return "wild_hog";
        case 0x671d4603u: return "blackbuck";
        case 0x6afee60du: return "nilgai";
        case 0x8ff3825fu: return "sambar";
        case 0xa422c7f7u: return "barasingha";
        case 0xb1edae05u: return "ankole_watusi";
        case 0xb99fe58fu: return "rockymountain_elk";
        case 0xbb3667f2u: return "scimitar_horned_oryx";
        case 0xbe4b71ccu: return "desert_bighorn_sheep";
        case 0xcb0da701u: return "axis_deer";
        case 0xd9ca14cau: return "plains_bison";
        case 0xfc491917u: return "whitetail_deer";
        default: return NULL;
    }
}

static int patch_animal_data(AdfFile *adf, const COTWReserveMeta *reserve,
                             uint32_t mode, PopulationPatchStats *stats,
                             uint32_t *changed_count) {
    const AdfInstance *root_instance = NULL;
    const AdfType *population_type, *group_type, *animal_type;
    const AdfMember *populations, *groups, *animals;
    const AdfMember *gender, *weight, *score, *flags, *scripted, *seed;
    const AdfMember *name_hash;
    size_t i, p, pop_items_at, pop_count;
    size_t group_items_at, group_count, animal_items_at, animal_count;
    size_t population_size, group_size, animal_size;
    uint32_t changed = 0;

    for (i = 0; i < adf->instance_count; i++) {
        if (find_member(adf, adf->instances[i].type_hash, "Populations")) {
            root_instance = &adf->instances[i];
            break;
        }
    }
    if (!root_instance) return 0;

    populations = find_member(adf, root_instance->type_hash, "Populations");
    if (!get_array_type(adf, populations, &population_type)) return 0;
    groups = find_member(adf, population_type->hash, "Groups");
    if (!get_array_type(adf, groups, &group_type)) return 0;
    animals = find_member(adf, group_type->hash, "Animals");
    if (!get_array_type(adf, animals, &animal_type)) return 0;

    gender = find_member(adf, animal_type->hash, "Gender");
    weight = find_member(adf, animal_type->hash, "Weight");
    score = find_member(adf, animal_type->hash, "Score");
    flags = find_member(adf, animal_type->hash, "FeatureModifiers");
    scripted = find_member(adf, animal_type->hash, "IsScripted");
    seed = find_member(adf, animal_type->hash, "VisualVariationSeed");
    if (!seed) seed = find_member(adf, animal_type->hash, "VariationSeed");
    name_hash = find_member(adf, population_type->hash, "NameHashId");

    if ((reserve->id == 22 && (!name_hash || name_hash->size != 4u)) ||
        !gender || !weight || !score || !seed ||
        gender->size > 4u || weight->size != 4u ||
        score->size != 4u || seed->size != 4u ||
        (flags && flags->size != 1u && flags->size != 4u)) return 0;

    population_size = population_type->size;
    group_size = group_type->size;
    animal_size = animal_type->size;
    if (!population_size || !group_size || !animal_size) return 0;

    if (!array_at(adf, root_instance->offset,
                  root_instance->offset + populations->offset,
                  population_size, &pop_items_at, &pop_count)) return 0;

    /* Legacy reserves use their validated population order; Texas resolves NameHashId. */
    if (pop_count != reserve->count) return 0;

    for (p = 0; p < pop_count; p++) {
        size_t population_at = pop_items_at + p * population_size;
        const char *species_name = reserve->species[p];
        const COTWSpeciesMeta *meta;
        AnimalCandidate best_male = {0, 0.0f, 0};
        AnimalCandidate second_male = {0, 0.0f, 0};
        AnimalCandidate best_female = {0, 0.0f, 0};
        AnimalCandidate second_female = {0, 0.0f, 0};
        int existing_go_male = 0, existing_go_female = 0;
        int made_go_male = 0, made_go_female = 0;
        size_t g;

        if (reserve->id == 22) {
            uint32_t name_hash_value = 0;
            if (!read_int_field(adf->data, adf->size,
                                population_at + name_hash->offset,
                                name_hash->size, &name_hash_value)) return 0;
            species_name = reserve22_species_from_hash(name_hash_value);
            if (!species_name) continue;
        }
        meta = find_species_meta(species_name);
        if (!meta) continue;

        if (!array_at(adf, root_instance->offset,
                      population_at + groups->offset,
                      group_size, &group_items_at, &group_count)) return 0;

        for (g = 0; g < group_count; g++) {
            size_t a;
            size_t group_at = group_items_at + g * group_size;
            if (!array_at(adf, root_instance->offset,
                          group_at + animals->offset,
                          animal_size, &animal_items_at, &animal_count)) return 0;

            for (a = 0; a < animal_count; a++) {
                size_t animal_at = animal_items_at + a * animal_size;
                uint32_t gender_value = 0, flags_value = 0, scripted_value = 0;
                float animal_score = 0.0f;

                if (!read_int_field(adf->data, adf->size,
                                    animal_at + gender->offset, gender->size,
                                    &gender_value)) return 0;

                if (flags && !read_int_field(adf->data, adf->size,
                                             animal_at + flags->offset, flags->size,
                                             &flags_value)) return 0;

                if (scripted && !read_int_field(adf->data, adf->size,
                                                animal_at + scripted->offset,
                                                scripted->size, &scripted_value)) return 0;

                if (flags_value & 1u) {
                    if (gender_value == 1u) existing_go_male = 1;
                    if (gender_value == 2u) existing_go_female = 1;
                    continue;
                }
                if (scripted_value != 0u) continue;

                if (!read_float_field(adf->data, adf->size,
                                      animal_at + score->offset, &animal_score)) {
                    animal_score = -1.0f;
                }

                if (gender_value == 1u) {
                    candidate_add(&best_male, &second_male, animal_at, animal_score);
                } else if (gender_value == 2u) {
                    candidate_add(&best_female, &second_female, animal_at, animal_score);
                }
                if (stats) stats->animals_seen++;
            }
        }

        if ((mode & POPULATION_PATCH_GREAT_ONES) && flags) {
            if ((meta->flags & META_GO_MALE) && !existing_go_male && best_male.valid) {
                uint32_t current_flags = 0;
                if (read_int_field(adf->data, adf->size,
                                   best_male.offset + flags->offset, flags->size,
                                   &current_flags) &&
                    write_int_field((uint8_t *)adf->data, adf->size,
                                    best_male.offset + flags->offset, flags->size,
                                    current_flags | 1u) &&
                    write_int_field((uint8_t *)adf->data, adf->size,
                                    best_male.offset + seed->offset, seed->size,
                                    meta->go_male_seed)) {
                    if (meta->flags & META_GO_MALE_STATS) {
                        write_float_field((uint8_t *)adf->data, adf->size,
                                          best_male.offset + weight->offset,
                                          meta->go_male_weight);
                        write_float_field((uint8_t *)adf->data, adf->size,
                                          best_male.offset + score->offset,
                                          meta->go_male_score);
                    }
                    made_go_male = 1;
                    changed++;
                    if (stats) stats->great_ones_created++;
                }
            }

            if ((meta->flags & META_GO_FEMALE) && !existing_go_female && best_female.valid) {
                uint32_t current_flags = 0;
                if (read_int_field(adf->data, adf->size,
                                   best_female.offset + flags->offset, flags->size,
                                   &current_flags) &&
                    write_int_field((uint8_t *)adf->data, adf->size,
                                    best_female.offset + flags->offset, flags->size,
                                    current_flags | 1u) &&
                    write_int_field((uint8_t *)adf->data, adf->size,
                                    best_female.offset + seed->offset, seed->size,
                                    meta->go_female_seed)) {
                    if (meta->flags & META_GO_FEMALE_STATS) {
                        write_float_field((uint8_t *)adf->data, adf->size,
                                          best_female.offset + weight->offset,
                                          meta->go_female_weight);
                        write_float_field((uint8_t *)adf->data, adf->size,
                                          best_female.offset + score->offset,
                                          meta->go_female_score);
                    }
                    made_go_female = 1;
                    changed++;
                    if (stats) stats->great_ones_created++;
                }
            }
        }

        if (mode & POPULATION_PATCH_RARE) {
            AnimalCandidate rare_male = (made_go_male ? second_male : best_male);
            AnimalCandidate rare_female = (made_go_female ? second_female : best_female);

            if ((meta->flags & META_RARE_MALE) && rare_male.valid) {
                uint32_t current_seed = rd32(adf->data + rare_male.offset + seed->offset);
                if (current_seed != meta->rare_male_seed &&
                    write_int_field((uint8_t *)adf->data, adf->size,
                                    rare_male.offset + seed->offset, seed->size,
                                    meta->rare_male_seed)) {
                    changed++;
                    if (stats) stats->rare_furs_created++;
                }
            }

            if ((meta->flags & META_RARE_FEMALE) && rare_female.valid) {
                uint32_t current_seed = rd32(adf->data + rare_female.offset + seed->offset);
                if (current_seed != meta->rare_female_seed &&
                    write_int_field((uint8_t *)adf->data, adf->size,
                                    rare_female.offset + seed->offset, seed->size,
                                    meta->rare_female_seed)) {
                    changed++;
                    if (stats) stats->rare_furs_created++;
                }
            }
        }
    }

    *changed_count = changed;
    return 1;
}

static int read_whole_file(const char *path, uint8_t **buffer, size_t *length,
                           struct stat *stat_out) {
    int fd;
    struct stat st;
    uint8_t *data;
    size_t done = 0;

    if (!path || !buffer || !length) return 0;
    fd = open(path, O_RDONLY);
    if (fd < 0) return 0;
    if (fstat(fd, &st) != 0 || st.st_size <= 0 ||
        (uint64_t)st.st_size > MAX_POP_FILE_SIZE) {
        close(fd);
        return 0;
    }

    data = (uint8_t *)malloc((size_t)st.st_size);
    if (!data) {
        close(fd);
        return 0;
    }

    while (done < (size_t)st.st_size) {
        ssize_t n = read(fd, data + done, (size_t)st.st_size - done);
        if (n <= 0) {
            free(data);
            close(fd);
            return 0;
        }
        done += (size_t)n;
    }
    close(fd);

    *buffer = data;
    *length = (size_t)st.st_size;
    if (stat_out) *stat_out = st;
    return 1;
}

static int write_all(int fd, const uint8_t *data, size_t length) {
    size_t done = 0;
    while (done < length) {
        ssize_t n = write(fd, data + done, length - done);
        if (n <= 0) return 0;
        done += (size_t)n;
    }
    return 1;
}

static int write_atomic(const char *path, const uint8_t *data, size_t length,
                        mode_t mode) {
    char temp_path[PATH_MAX];
    int fd, ok;
    if (snprintf(temp_path, sizeof(temp_path), "%s%s", path, TEMP_SUFFIX) >=
        (int)sizeof(temp_path)) return 0;

    fd = open(temp_path, O_WRONLY | O_CREAT | O_TRUNC, mode ? mode : 0600);
    if (fd < 0) return 0;
    fchmod(fd, mode ? mode : 0600);
    ok = write_all(fd, data, length);
    if (ok) fsync(fd);
    close(fd);

    if (!ok || rename(temp_path, path) != 0) {
        unlink(temp_path);
        return 0;
    }
    return 1;
}

static int ensure_backup(const char *path, const uint8_t *original,
                         size_t length, mode_t mode) {
    char backup_path[PATH_MAX];
    int fd, ok;

    if (snprintf(backup_path, sizeof(backup_path), "%s%s", path,
                 BACKUP_SUFFIX) >= (int)sizeof(backup_path)) return 0;

    if (access(backup_path, F_OK) == 0) return 1;

    fd = open(backup_path, O_WRONLY | O_CREAT | O_EXCL, mode ? mode : 0600);
    if (fd < 0) return access(backup_path, F_OK) == 0;
    fchmod(fd, mode ? mode : 0600);
    ok = write_all(fd, original, length);
    if (ok) fsync(fd);
    close(fd);

    if (!ok) {
        unlink(backup_path);
        return 0;
    }
    return 1;
}

static int patch_population_file(const char *path, int reserve_id,
                                 uint32_t mode, PopulationPatchStats *stats) {
    const COTWReserveMeta *reserve = find_reserve(reserve_id);
    uint8_t *file = NULL, *output = NULL;
    size_t file_size = 0, output_size = 0;
    struct stat st;
    SavePayload payload;
    AdfFile adf;
    uint32_t changed = 0;
    int ok = 0;

    memset(&payload, 0, sizeof(payload));
    if (!reserve || !read_whole_file(path, &file, &file_size, &st)) return 0;
    if (!decode_save_payload(file, file_size, &payload) ||
        !parse_adf(payload.plain, payload.plain_size, &adf)) {
        free(payload.plain);
        free(file);
        return 0;
    }

    if (patch_animal_data(&adf, reserve, mode, stats, &changed) && changed > 0 &&
        encode_save_payload(&payload, &output, &output_size)) {
        if (ensure_backup(path, file, file_size, st.st_mode & 0777) &&
            write_atomic(path, output, output_size, st.st_mode & 0777)) {
            ok = 1;
            if (stats) stats->files_patched++;
        }
    }

    free_adf(&adf);
    free(output);
    free(payload.plain);
    free(file);
    return ok;
}

static int parse_population_filename(const char *name, int *reserve_id) {
    const char *p;
    int value = 0;
    if (!name || !reserve_id || strncmp(name, FILE_PREFIX, 18) != 0) return 0;
    if (strstr(name, ".COTWMenu.") || strstr(name, ".bak") ||
        strstr(name, ".tmp")) return 0;

    p = name + 18;
    if (*p < '0' || *p > '9') return 0;
    while (*p >= '0' && *p <= '9') {
        value = value * 10 + (*p - '0');
        if (value > 1000) return 0;
        p++;
    }
    if (*p == '-') {
        p++;
        if (*p < '0' || *p > '9') return 0;
        while (*p >= '0' && *p <= '9') p++;
    }
    if (*p != '\0' && *p != '.') return 0;
    *reserve_id = value;
    return 1;
}

static int is_population_file(const char *name) {
    int id;
    return parse_population_filename(name, &id);
}

static int is_profile_file(const char *name) {
    return name && strncmp(name, "thp_player_profile", 18) == 0 &&
           !strstr(name, ".COTWMenu.") && !strstr(name, ".bak") &&
           !strstr(name, ".tmp");
}

static int directory_has_population(const char *path) {
    DIR *dir = opendir(path);
    struct dirent *entry;
    int found = 0;
    char slots[PATH_MAX];

    if (dir) {
        while ((entry = readdir(dir)) != NULL) {
            if (is_population_file(entry->d_name) || is_profile_file(entry->d_name)) {
                found = 1;
                break;
            }
        }
        closedir(dir);
    }
    if (found) return 1;

    if (snprintf(slots, sizeof(slots), "%s/slots", path) >= (int)sizeof(slots))
        return 0;
    dir = opendir(slots);
    if (!dir) return 0;
    while ((entry = readdir(dir)) != NULL) {
        if (is_population_file(entry->d_name) || is_profile_file(entry->d_name)) {
            found = 1;
            break;
        }
    }
    closedir(dir);
    return found;
}

static int find_save_directory(char *out, size_t out_size) {
    const char *direct[] = {"/savedata0", "/savedata1", "/savedata0/CUSA08661"};
    size_t i;
    DIR *home;
    struct dirent *entry;

    for (i = 0; i < sizeof(direct) / sizeof(direct[0]); i++) {
        if (directory_has_population(direct[i])) {
            if (snprintf(out, out_size, "%s", direct[i]) >= (int)out_size) return 0;
            return 1;
        }
    }

    home = opendir("/user/home");
    if (!home) return 0;
    while ((entry = readdir(home)) != NULL) {
        char candidate[PATH_MAX];
        if (entry->d_name[0] == '.') continue;
        if (snprintf(candidate, sizeof(candidate),
                     "/user/home/%s/savedata/CUSA08661", entry->d_name) >=
            (int)sizeof(candidate)) continue;
        if (directory_has_population(candidate)) {
            closedir(home);
            if (snprintf(out, out_size, "%s", candidate) >= (int)out_size) return 0;
            return 1;
        }
    }
    closedir(home);
    return 0;
}


static int inline_array_at(const AdfFile *adf, size_t base,
                           const AdfMember *member, size_t *array_at,
                           size_t *count, size_t *stride,
                           const AdfType **element_type) {
    const AdfType *array_type, *element;
    size_t bytes;
    if (!adf || !member || !array_at || !count || !stride) return 0;
    array_type = find_type(adf, member->type_hash);
    if (!array_type || array_type->meta != 4u || !array_type->element_len) return 0;
    element = find_type(adf, array_type->element_hash);
    if (element && element->size) {
        if (array_type->element_len > SIZE_MAX / element->size) return 0;
        *stride = element->size;
    } else {
        /* Primitive ADF element types (uint32/uint8) may not have a
           standalone type record. Derive their width from the fixed array. */
        if (array_type->size % array_type->element_len != 0u) return 0;
        *stride = array_type->size / array_type->element_len;
        if (!*stride) return 0;
    }
    if (array_type->element_len > SIZE_MAX / *stride) return 0;
    bytes = (size_t)array_type->element_len * *stride;
    if (array_type->size < bytes || base > SIZE_MAX - member->offset) return 0;
    *array_at = base + member->offset;
    *count = array_type->element_len;
    if (!range_ok(adf->size, *array_at, bytes)) return 0;
    if (element_type) *element_type = element;
    return 1;
}

static int find_hash_in_inline(const uint8_t *data, size_t size,
                               size_t array_at, size_t count,
                               size_t stride, uint32_t hash) {
    size_t i;
    for (i = 0; i < count; i++) {
        size_t at = array_at + i * stride;
        if (!range_ok(size, at, 4u)) return -1;
        if (rd32(data + at) == hash) return (int)i;
    }
    return -1;
}

static int next_inline_slot(const uint8_t *data, size_t size,
                            size_t array_at, size_t count, size_t stride,
                            size_t *slot) {
    size_t i, last = SIZE_MAX;
    if (!slot || !count || stride < 4u) return 0;
    for (i = 0; i < count; i++) {
        size_t at = array_at + i * stride;
        if (!range_ok(size, at, 4u)) return 0;
        if (rd32(data + at) != 0u) last = i;
    }
    *slot = (last == SIZE_MAX) ? 0u : last + 1u;
    return *slot < count;
}

static int add_profile_equipment(AdfFile *adf, const COTWEquipmentMeta *items,
                                 size_t item_count, int is_weapon,
                                 EquipmentPatchStats *stats,
                                 uint32_t *changed_count) {
    const AdfInstance *profile = NULL;
    const AdfType *weapon_element = NULL;
    const AdfMember *unlocked_m, *owned_m, *amount_m, *weapon_data_m;
    const AdfMember *weapon_hash_m = NULL, *purchase_time_m = NULL;
    const AdfMember *vital_distance_m = NULL;
    size_t unlocked_at, unlocked_count, unlocked_stride;
    size_t owned_at, owned_count, owned_stride;
    size_t amount_at, amount_count, amount_stride;
    size_t weapon_data_at = 0, weapon_data_count = 0, weapon_data_stride = 0;
    size_t i, changed = 0;
    const AdfType *unlocked_element, *owned_element, *amount_element;

    for (i = 0; i < adf->instance_count; i++) {
        if (find_member(adf, adf->instances[i].type_hash, "EquipmentUnlocked") &&
            find_member(adf, adf->instances[i].type_hash, "EquipmentOwned") &&
            find_member(adf, adf->instances[i].type_hash, "EquipmentAmount")) {
            profile = &adf->instances[i];
            break;
        }
    }
    if (!profile) return 0;

    unlocked_m = find_member(adf, profile->type_hash, "EquipmentUnlocked");
    owned_m = find_member(adf, profile->type_hash, "EquipmentOwned");
    amount_m = find_member(adf, profile->type_hash, "EquipmentAmount");
    weapon_data_m = find_member(adf, profile->type_hash, "WeaponData");

    if (!inline_array_at(adf, profile->offset, unlocked_m, &unlocked_at,
                         &unlocked_count, &unlocked_stride, &unlocked_element) ||
        !inline_array_at(adf, profile->offset, owned_m, &owned_at,
                         &owned_count, &owned_stride, &owned_element) ||
        !inline_array_at(adf, profile->offset, amount_m, &amount_at,
                         &amount_count, &amount_stride, &amount_element)) return 0;

    if (unlocked_stride != 4u || owned_stride != 4u || amount_stride != 4u ||
        (unlocked_element && unlocked_element->size != 4u) ||
        (owned_element && owned_element->size != 4u) ||
        (amount_element && amount_element->size != 4u) ||
        owned_count != amount_count) return 0;

    if (is_weapon) {
        if (!inline_array_at(adf, profile->offset, weapon_data_m,
                             &weapon_data_at, &weapon_data_count,
                             &weapon_data_stride, &weapon_element)) return 0;
        if (!weapon_element || weapon_element->meta != 1u ||
            weapon_data_stride != weapon_element->size) return 0;
        weapon_hash_m = find_member(adf, weapon_element->hash, "EquipmentHash");
        purchase_time_m = find_member(adf, weapon_element->hash, "PurchaseTimestamp");
        vital_distance_m = find_member(adf, weapon_element->hash,
                                       "FurthestVitalOrganShotDistance");
        if (!weapon_hash_m || !purchase_time_m || !vital_distance_m ||
            weapon_hash_m->size != 4u || purchase_time_m->size != 4u ||
            vital_distance_m->size != 4u) return 0;
    }

    for (i = 0; i < item_count; i++) {
        const COTWEquipmentMeta *item = &items[i];
        int unlocked_slot = find_hash_in_inline(adf->data, adf->size,
                                                unlocked_at, unlocked_count,
                                                unlocked_stride, item->hash);
        int owned_slot = find_hash_in_inline(adf->data, adf->size,
                                             owned_at, owned_count,
                                             owned_stride, item->hash);

        if (unlocked_slot < 0) {
            size_t slot;
            if (!next_inline_slot(adf->data, adf->size, unlocked_at,
                                  unlocked_count, unlocked_stride, &slot)) return 0;
            wr32((uint8_t *)adf->data + unlocked_at + slot * unlocked_stride,
                 item->hash);
            changed++;
            if (stats) stats->items_unlocked++;
        }

        if (owned_slot < 0) {
            size_t slot;
            if (!next_inline_slot(adf->data, adf->size, owned_at,
                                  owned_count, owned_stride, &slot) ||
                slot >= amount_count) return 0;
            wr32((uint8_t *)adf->data + owned_at + slot * owned_stride, item->hash);
            wr32((uint8_t *)adf->data + amount_at + slot * amount_stride,
                 item->amount ? item->amount : 1u);
            changed++;
            if (stats) stats->items_added++;
        } else {
            uint32_t current_amount = rd32(adf->data + amount_at +
                                           (size_t)owned_slot * amount_stride);
            if (current_amount < item->amount) {
                wr32((uint8_t *)adf->data + amount_at +
                     (size_t)owned_slot * amount_stride,
                     item->amount ? item->amount : 1u);
                changed++;
                if (stats) stats->items_topped_up++;
            }
            if (stats) stats->already_owned++;
        }

        if (is_weapon) {
            size_t j;
            int found = 0;
            for (j = 0; j < weapon_data_count; j++) {
                size_t entry_at = weapon_data_at + j * weapon_data_stride;
                uint32_t existing = rd32(adf->data + entry_at + weapon_hash_m->offset);
                if (existing == item->hash) {
                    found = 1;
                    break;
                }
            }

            if (!found) {
                size_t empty_slot = SIZE_MAX;
                for (j = 0; j < weapon_data_count; j++) {
                    size_t entry_at = weapon_data_at + j * weapon_data_stride;
                    if (rd32(adf->data + entry_at + weapon_hash_m->offset) == 0u) {
                        empty_slot = j;
                        break;
                    }
                }
                if (empty_slot == SIZE_MAX) return 0;
                {
                    size_t entry_at = weapon_data_at + empty_slot * weapon_data_stride;
                    uint8_t *entry = (uint8_t *)adf->data + entry_at;
                    memset(entry, 0, weapon_data_stride);
                    wr32(entry + weapon_hash_m->offset, item->hash);
                    wr32(entry + purchase_time_m->offset, (uint32_t)time(NULL));
                    write_float_field(entry, weapon_data_stride,
                                      vital_distance_m->offset, -1.0f);
                    changed++;
                    if (stats) stats->weapon_records_added++;
                }
            }
        }
    }

    *changed_count = (uint32_t)changed;
    return 1;
}

static int find_profile_path(const char *directory, char *out, size_t out_size) {
    const char *preferred[] = {"thp_player_profile_adf", "thp_player_profile"};
    size_t i;
    DIR *dir;
    struct dirent *entry;
    char slots[PATH_MAX];

    for (i = 0; i < sizeof(preferred) / sizeof(preferred[0]); i++) {
        if (snprintf(out, out_size, "%s/%s", directory, preferred[i]) >=
            (int)out_size) return 0;
        if (access(out, F_OK) == 0) return 1;
    }

    dir = opendir(directory);
    if (dir) {
        while ((entry = readdir(dir)) != NULL) {
            if (!is_profile_file(entry->d_name)) continue;
            if (snprintf(out, out_size, "%s/%s", directory, entry->d_name) <
                (int)out_size && access(out, F_OK) == 0) {
                closedir(dir);
                return 1;
            }
        }
        closedir(dir);
    }

    if (snprintf(slots, sizeof(slots), "%s/slots", directory) >=
        (int)sizeof(slots)) return 0;
    dir = opendir(slots);
    if (!dir) return 0;
    while ((entry = readdir(dir)) != NULL) {
        if (!is_profile_file(entry->d_name)) continue;
        if (snprintf(out, out_size, "%s/%s", slots, entry->d_name) <
            (int)out_size && access(out, F_OK) == 0) {
            closedir(dir);
            return 1;
        }
    }
    closedir(dir);
    return 0;
}

static int profile_patch_file(const char *path, const COTWEquipmentMeta *items,
                              size_t item_count, int is_weapon,
                              EquipmentPatchStats *stats) {
    uint8_t *file = NULL, *output = NULL;
    size_t file_size = 0, output_size = 0;
    struct stat st;
    SavePayload payload;
    AdfFile adf;
    uint32_t changed = 0;
    int ok = 0;

    memset(&payload, 0, sizeof(payload));
    if (!read_whole_file(path, &file, &file_size, &st)) return 0;
    if (!decode_save_payload(file, file_size, &payload) ||
        !parse_adf(payload.plain, payload.plain_size, &adf)) {
        free(payload.plain);
        free(file);
        return 0;
    }

    if (add_profile_equipment(&adf, items, item_count, is_weapon,
                              stats, &changed) && changed > 0 &&
        encode_save_payload(&payload, &output, &output_size)) {
        if (ensure_backup(path, file, file_size, st.st_mode & 0777) &&
            write_atomic(path, output, output_size, st.st_mode & 0777)) {
            ok = 1;
            if (stats) stats->files_patched++;
        }
    }

    free_adf(&adf);
    free(output);
    free(payload.plain);
    free(file);
    return ok;
}

int profile_give_all_weapons(EquipmentPatchStats *stats) {
    char directory[PATH_MAX], path[PATH_MAX];
    EquipmentPatchStats local;
    memset(&local, 0, sizeof(local));
    if (stats) memset(stats, 0, sizeof(*stats));
    if (!find_save_directory(directory, sizeof(directory)) ||
        !find_profile_path(directory, path, sizeof(path))) return 0;
    if (!profile_patch_file(path, cotw_weapons, COTW_WEAPON_COUNT, 1, &local)) {
        if (stats) *stats = local;
        return 0;
    }
    if (stats) *stats = local;
    return 1;
}

int profile_give_all_ammo(EquipmentPatchStats *stats) {
    char directory[PATH_MAX], path[PATH_MAX];
    EquipmentPatchStats local;
    memset(&local, 0, sizeof(local));
    if (stats) memset(stats, 0, sizeof(*stats));
    if (!find_save_directory(directory, sizeof(directory)) ||
        !find_profile_path(directory, path, sizeof(path))) return 0;
    if (!profile_patch_file(path, cotw_ammo, COTW_AMMO_COUNT, 0, &local)) {
        if (stats) *stats = local;
        return 0;
    }
    if (stats) *stats = local;
    return 1;
}

static void patch_populations_in_directory(const char *directory,
                                              uint32_t mode,
                                              PopulationPatchStats *local) {
    DIR *dir = opendir(directory);
    struct dirent *entry;
    if (!dir) return;

    while ((entry = readdir(dir)) != NULL) {
        int reserve_id;
        char path[PATH_MAX];
        if (!parse_population_filename(entry->d_name, &reserve_id)) continue;
        local->files_seen++;

        if (!find_reserve(reserve_id) ||
            snprintf(path, sizeof(path), "%s/%s", directory, entry->d_name) >=
                (int)sizeof(path) ||
            !patch_population_file(path, reserve_id, mode, local)) {
            local->files_skipped++;
        }
    }
    closedir(dir);
}

int population_patch_all(uint32_t mode, PopulationPatchStats *stats) {
    char directory[PATH_MAX], slots[PATH_MAX];
    PopulationPatchStats local;

    memset(&local, 0, sizeof(local));
    if (stats) memset(stats, 0, sizeof(*stats));
    if (!(mode & (POPULATION_PATCH_RARE | POPULATION_PATCH_GREAT_ONES)) ||
        !find_save_directory(directory, sizeof(directory))) {
        if (stats) *stats = local;
        return 0;
    }

    patch_populations_in_directory(directory, mode, &local);
    if (snprintf(slots, sizeof(slots), "%s/slots", directory) <
        (int)sizeof(slots))
        patch_populations_in_directory(slots, mode, &local);

    if (stats) *stats = local;
    return local.files_patched > 0;
}

static void restore_backups_in_directory(const char *directory,
                                          PopulationPatchStats *local) {
    DIR *dir = opendir(directory);
    struct dirent *entry;
    if (!dir) return;

    while ((entry = readdir(dir)) != NULL) {
        size_t name_len = strlen(entry->d_name);
        size_t suffix_len = sizeof(BACKUP_SUFFIX) - 1u;
        char backup_path[PATH_MAX], original_path[PATH_MAX];
        uint8_t *backup = NULL;
        size_t backup_size = 0;
        struct stat st;

        if (name_len <= suffix_len ||
            strcmp(entry->d_name + name_len - suffix_len, BACKUP_SUFFIX) != 0)
            continue;

        if (snprintf(backup_path, sizeof(backup_path), "%s/%s",
                     directory, entry->d_name) >= (int)sizeof(backup_path) ||
            snprintf(original_path, sizeof(original_path), "%s/%.*s",
                     directory, (int)(name_len - suffix_len), entry->d_name) >=
                     (int)sizeof(original_path)) {
            local->files_skipped++;
            continue;
        }

        if (!read_whole_file(backup_path, &backup, &backup_size, &st)) {
            local->files_skipped++;
            continue;
        }

        if (write_atomic(original_path, backup, backup_size, st.st_mode & 0777))
            local->files_patched++;
        else
            local->files_skipped++;
        free(backup);
    }
    closedir(dir);
}

int population_restore_all(PopulationPatchStats *stats) {
    char directory[PATH_MAX], slots[PATH_MAX];
    PopulationPatchStats local;

    memset(&local, 0, sizeof(local));
    if (stats) memset(stats, 0, sizeof(*stats));
    if (!find_save_directory(directory, sizeof(directory))) return 0;

    restore_backups_in_directory(directory, &local);
    if (snprintf(slots, sizeof(slots), "%s/slots", directory) <
        (int)sizeof(slots))
        restore_backups_in_directory(slots, &local);

    if (stats) *stats = local;
    return local.files_patched > 0;
}
