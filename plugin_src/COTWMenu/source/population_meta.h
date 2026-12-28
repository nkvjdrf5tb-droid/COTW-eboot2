/* Generated from public COTW species metadata; seed values verified against the game's LCG. */
#ifndef COTW_POPULATION_META_H
#define COTW_POPULATION_META_H
#include <stdint.h>
#include <stddef.h>
#define META_RARE_MALE 1u
#define META_RARE_FEMALE 2u
#define META_GO_MALE 4u
#define META_GO_FEMALE 8u
#define META_GO_MALE_STATS 16u
#define META_GO_FEMALE_STATS 32u
typedef struct { const char *name; uint32_t rare_male_seed, rare_female_seed, go_male_seed, go_female_seed; float go_male_weight, go_male_score, go_female_weight, go_female_score; uint32_t flags; } COTWSpeciesMeta;
typedef struct { int id; const char *key; const char *const *species; size_t count; } COTWReserveMeta;
static const char *const reserve_0_species[] = {"wild_boar", "eu_rabbit", "fallow_deer", "eu_bison", "roe_deer", "red_fox", "pheasant", "canada_goose", "red_deer"};
static const char *const reserve_1_species[] = {"moose", "jackrabbit", "mallard", "wild_turkey", "black_bear", "roosevelt_elk", "coyote", "blacktail_deer", "whitetail_deer"};
static const char *const reserve_2_species[] = {"siberian_musk_deer", "moose", "wild_boar", "reindeer", "eurasian_lynx", "eurasian_brown_bear", "western_capercaillie", "gray_wolf"};
static const char *const reserve_3_species[] = {"eurasian_wigeon", "blue_wildebeest", "sidestriped_jackal", "gemsbok", "lesser_kudu", "scrub_hare", "lion", "warthog", "cape_buffalo", "springbok"};
static const char *const reserve_4_species[] = {"red_deer", "water_buffalo", "puma", "blackbuck", "cinnamon_teal", "collared_peccary", "mule_deer", "axis_deer"};
static const char *const reserve_6_species[] = {"harlequin_duck", "moose", "red_fox", "caribou", "canada_goose", "grizzly_bear", "gray_wolf", "plains_bison"};
static const char *const reserve_8_species[] = {"southeastern_ibex", "iberian_wolf", "red_deer", "iberian_mouflon", "wild_boar", "beceite_ibex", "eu_hare", "roe_deer", "ronda_ibex", "pheasant", "gredos_ibex"};
static const char *const reserve_9_species[] = {"prong_horn", "puma", "mountain_goat", "bighorn_sheep", "wild_turkey", "black_bear", "mule_deer", "rockymountain_elk", "blacktail_deer", "plains_bison"};
static const char *const reserve_10_species[] = {"moose", "red_deer", "eu_rabbit", "feral_pig", "fallow_deer", "chamois", "mallard", "wild_turkey", "sika_deer", "feral_goat", "tahr"};
static const char *const reserve_11_species[] = {"mexican_bobcat", "rio_grande_turkey", "prong_horn", "desert_bighorn_sheep", "collared_peccary", "antelope_jackrabbit", "mule_deer", "coyote", "pheasant", "whitetail_deer"};
static const char *const reserve_12_species[] = {"feral_pig", "raccoon", "eastern_cottontail_rabbit", "northern_bobwhite_quail", "eastern_wild_turkey", "gray_fox", "black_bear", "american_alligator", "green_wing_teal", "whitetail_deer"};
static const char *const reserve_13_species[] = {"mallard", "rock_ptarmigan", "eurasian_wigeon", "moose", "goldeneye", "mountain_hare", "tufted_duck", "black_grouse", "tundra_bean_goose", "willow_ptarmigan", "eurasian_lynx", "hazel_grouse", "eurasian_brown_bear", "eurasian_teal", "western_capercaillie", "canada_goose", "greylag_goose", "whitetail_deer", "raccoon_dog"};
static const char *const reserve_14_species[] = {"mallard", "moose", "goldeneye", "raccoon", "eastern_cottontail_rabbit", "northern_bobwhite_quail", "eastern_wild_turkey", "gray_fox", "red_fox", "black_bear", "bobcat", "coyote", "pheasant", "green_wing_teal", "whitetail_deer"};
static const char *const reserve_16_species[] = {"hog_deer", "fallow_deer", "red_deer", "feral_pig", "magpie_goose", "eastern_grey_kangaroo", "red_fox", "sambar", "banteng", "saltwater_crocodile", "feral_goat", "stubble_quail", "axis_deer", "javan_rusa"};
static const char *const reserve_17_species[] = {"blue_sheep", "water_buffalo", "snow_leopard", "blackbuck", "nilgai", "tibetan_fox", "wild_yak", "northern_red_muntjac", "barasingha", "woolly_hare", "bengal_tiger", "greylag_goose", "tahr"};
static const char *const reserve_18_species[] = {"mallard", "eurasian_wigeon", "goldeneye", "eu_rabbit", "raccoon", "tufted_duck", "black_grouse", "tundra_bean_goose", "red_fox", "eurasian_teal", "gadwall", "pheasant", "greylag_goose", "ferruginous_duck", "raccoon_dog"};
static const char *const reserve_19_species[] = {"mallard", "manitoban_elk", "moose", "woodland_caribou", "prong_horn", "wood_bison", "wood_duck", "northern_pintail", "mountain_goat", "bighorn_sheep", "black_bear", "mule_deer", "snow_goose", "pheasant", "canada_goose", "gray_wolf", "dusky_grouse", "whitetail_deer", "north_american_beaver"};
static const char *const reserve_20_species[] = {"eurasian_wigeon", "eurasian_woodcock", "fallow_deer", "red_deer", "mountain_hare", "black_grouse", "wild_boar", "wild_haggis", "red_fox", "eurasian_pine_marten", "western_capercaillie", "american_mink", "roe_deer", "european_badger", "sika_deer", "feral_goat", "pheasant", "red_grouse"};
static const char *const reserve_21_species[] = {"taruca", "western_mountain_coati", "puma", "ocelot", "cinnamon_teal", "collared_peccary", "vicuna", "spectacled_bear", "jaguar", "south_american_tapir", "black_caiman", "whitetail_deer", "capybara", "greater_grison"};
static const char *const reserve_22_species[] = {"ankole_watusi", "axis_deer", "barasingha", "blackbuck", "desert_bighorn_sheep", "fallow_deer", "nilgai", "pere_davids_deer", "plains_bison", "prong_horn", "rio_grande_turkey", "rockymountain_elk", "sambar", "scimitar_horned_oryx", "whitetail_deer", "wild_hog"};
static const COTWReserveMeta cotw_reserves[] = {
 {0, "hirsch", reserve_0_species, sizeof(reserve_0_species)/sizeof(reserve_0_species[0])},
 {1, "layton", reserve_1_species, sizeof(reserve_1_species)/sizeof(reserve_1_species[0])},
 {2, "medved", reserve_2_species, sizeof(reserve_2_species)/sizeof(reserve_2_species[0])},
 {3, "vurhonga", reserve_3_species, sizeof(reserve_3_species)/sizeof(reserve_3_species[0])},
 {4, "parque", reserve_4_species, sizeof(reserve_4_species)/sizeof(reserve_4_species[0])},
 {6, "yukon", reserve_6_species, sizeof(reserve_6_species)/sizeof(reserve_6_species[0])},
 {8, "cuatro", reserve_8_species, sizeof(reserve_8_species)/sizeof(reserve_8_species[0])},
 {9, "silver", reserve_9_species, sizeof(reserve_9_species)/sizeof(reserve_9_species[0])},
 {10, "teawaroa", reserve_10_species, sizeof(reserve_10_species)/sizeof(reserve_10_species[0])},
 {11, "rancho", reserve_11_species, sizeof(reserve_11_species)/sizeof(reserve_11_species[0])},
 {12, "mississippi", reserve_12_species, sizeof(reserve_12_species)/sizeof(reserve_12_species[0])},
 {13, "revontuli", reserve_13_species, sizeof(reserve_13_species)/sizeof(reserve_13_species[0])},
 {14, "newengland", reserve_14_species, sizeof(reserve_14_species)/sizeof(reserve_14_species[0])},
 {16, "emerald", reserve_16_species, sizeof(reserve_16_species)/sizeof(reserve_16_species[0])},
 {17, "sundarpatan", reserve_17_species, sizeof(reserve_17_species)/sizeof(reserve_17_species[0])},
 {18, "salzwiesen", reserve_18_species, sizeof(reserve_18_species)/sizeof(reserve_18_species[0])},
 {19, "alberta", reserve_19_species, sizeof(reserve_19_species)/sizeof(reserve_19_species[0])},
 {20, "scotland", reserve_20_species, sizeof(reserve_20_species)/sizeof(reserve_20_species[0])},
 {21, "peru", reserve_21_species, sizeof(reserve_21_species)/sizeof(reserve_21_species[0])},
 {22, "goodnight", reserve_22_species, sizeof(reserve_22_species)/sizeof(reserve_22_species[0])},
};
static const COTWSpeciesMeta cotw_species_meta[] = {
 {"american_alligator", 1332442689u, 1332442689u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"american_mink", 4285494849u, 4285494849u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"ankole_watusi", 0u, 0u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 0u},
 {"antelope_jackrabbit", 3301144129u, 3301144129u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"axis_deer", 4128798273u, 4128798273u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"banteng", 3301144129u, 4128798273u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"barasingha", 147748417u, 147748417u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"beceite_ibex", 3301144129u, 4128798273u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"bengal_tiger", 334394945u, 334394945u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"bighorn_sheep", 2832102977u, 2832102977u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"black_bear", 3301144129u, 3301144129u, 1317893697u, 0u, 350.00000f, 26.00000f, 92.50000f, 0.00000f, 23u},
 {"black_caiman", 2806871617u, 2806871617u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"black_grouse", 4285494849u, 1332442689u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"blackbuck", 2932766273u, 2533258817u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"blacktail_deer", 3301144129u, 3301144129u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"blue_sheep", 4263409217u, 4263409217u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"blue_wildebeest", 1937143361u, 2093839937u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"bobcat", 2474538561u, 2474538561u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"canada_goose", 1378186817u, 1378186817u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"cape_buffalo", 3905844801u, 3905844801u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"capybara", 4285494849u, 4285494849u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"caribou", 4286543425u, 1534359105u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"chamois", 1690531393u, 1690531393u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"cinnamon_teal", 1533572673u, 1690007105u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"collared_peccary", 3301144129u, 3301144129u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"coyote", 1593603649u, 1593603649u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"desert_bighorn_sheep", 2003662401u, 61175361u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"dusky_grouse", 3359405633u, 3972101697u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"eastern_cottontail_rabbit", 3301144129u, 3301144129u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"eastern_grey_kangaroo", 3301144129u, 3301144129u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"eastern_wild_turkey", 3301144129u, 3301144129u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"eu_bison", 3301144129u, 3301144129u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"eu_hare", 3189667393u, 3189667393u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"eu_rabbit", 3189667393u, 3189667393u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"eurasian_brown_bear", 1850701377u, 1850701377u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"eurasian_lynx", 3301144129u, 3301144129u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"eurasian_pine_marten", 1332704833u, 1332704833u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"eurasian_teal", 818181697u, 1175746113u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"eurasian_wigeon", 2473489985u, 2473489985u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"eurasian_woodcock", 1622701633u, 1622701633u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"european_badger", 4285494849u, 4285494849u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"fallow_deer", 1851160129u, 653424193u, 2245490241u, 0u, 120.50000f, 271.83300f, 40.00000f, 0.00000f, 23u},
 {"feral_goat", 1198224961u, 2160096833u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"feral_pig", 706442817u, 2073851457u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"ferruginous_duck", 2250536513u, 2250536513u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"gadwall", 3301144129u, 3972101697u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"gemsbok", 3974198849u, 3974198849u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"goldeneye", 1846703681u, 661485121u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"gray_fox", 3301144129u, 3301144129u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"gray_wolf", 3659757121u, 3659757121u, 4066866753u, 0u, 85.00000f, 41.00000f, 45.00000f, 0.00000f, 23u},
 {"greater_grison", 750351937u, 750351937u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"gredos_ibex", 3905844801u, 751924801u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"green_wing_teal", 3972101697u, 1175746113u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"greylag_goose", 550532673u, 550532673u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"grizzly_bear", 3905844801u, 820278849u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"harlequin_duck", 863925825u, 818181697u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"hazel_grouse", 1272018497u, 123041345u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"hog_deer", 2061661761u, 4003952193u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"iberian_mouflon", 1318417985u, 2316793409u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"iberian_wolf", 3301144129u, 3301144129u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"jackrabbit", 1332442689u, 1332442689u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"jaguar", 4263409217u, 4263409217u, 655324737u, 0u, 130.00000f, 47.00000f, 75.00000f, 0.00000f, 23u},
 {"javan_rusa", 1332442689u, 1332442689u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"lesser_kudu", 4263409217u, 2316793409u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"lion", 4016797249u, 4016797249u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"magpie_goose", 4271470145u, 4271470145u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"mallard", 1332442689u, 1332442689u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"manitoban_elk", 818181697u, 818181697u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"mexican_bobcat", 3301144129u, 3301144129u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"moose", 661485121u, 3287119425u, 1317893697u, 0u, 660.50000f, 238.07050f, 380.00000f, 0.00000f, 23u},
 {"mountain_goat", 3547756097u, 3547756097u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"mountain_hare", 1020098113u, 1020098113u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"mule_deer", 4285494849u, 4285494849u, 1317893697u, 0u, 220.50000f, 491.13250f, 90.00000f, 0.00000f, 23u},
 {"nilgai", 1332442689u, 1222014529u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"north_american_beaver", 3903747649u, 3903747649u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"northern_bobwhite_quail", 534935105u, 1802532417u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"northern_pintail", 2142205505u, 2142205505u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"northern_red_muntjac", 34698817u, 34698817u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"ocelot", 1191867969u, 1191867969u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"pere_davids_deer", 0u, 0u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 0u},
 {"pheasant", 1534359105u, 3144447553u, 2965796417u, 0u, 3.37500f, 25.85000f, 0.00000f, 0.00000f, 23u},
 {"plains_bison", 4285494849u, 4285494849u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"prong_horn", 35223105u, 2361488961u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"puma", 3301144129u, 3301144129u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"raccoon", 3233314369u, 2320791105u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"raccoon_dog", 4285494849u, 4285494849u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"red_deer", 1264088641u, 2861200961u, 1220965953u, 0u, 250.50000f, 259.15400f, 145.00000f, 0.00000f, 23u},
 {"red_fox", 3301144129u, 3301144129u, 4066866753u, 0u, 17.25000f, 17.25000f, 7.29000f, 0.00000f, 23u},
 {"red_grouse", 863401537u, 505837121u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"reindeer", 3189667393u, 3189667393u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"rio_grande_turkey", 1132361281u, 1132361281u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"rock_ptarmigan", 4217140801u, 235566657u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"rockymountain_elk", 1332442689u, 1332442689u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"roe_deer", 2091742785u, 647460417u, 1317893697u, 0u, 39.00000f, 143.97750f, 23.50000f, 0.00000f, 23u},
 {"ronda_ibex", 3301144129u, 1489139265u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"roosevelt_elk", 1593603649u, 3905844801u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"saltwater_crocodile", 3301144129u, 3301144129u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"sambar", 3301144129u, 1489663553u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"scimitar_horned_oryx", 0u, 0u, 3995301441u, 0u, 221.00000f, 233.12418f, 0.00000f, 0.00000f, 20u},
 {"scrub_hare", 1892972097u, 1892972097u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"siberian_musk_deer", 3301144129u, 3301144129u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"sidestriped_jackal", 3547493953u, 3547493953u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"sika_deer", 2632021569u, 2632021569u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"snow_goose", 2363061825u, 2363061825u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"snow_leopard", 691959361u, 691959361u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"south_american_tapir", 378238529u, 378238529u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"southeastern_ibex", 3189667393u, 1519285825u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"spectacled_bear", 1890874945u, 1890874945u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"springbok", 2048620097u, 4218189377u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"stubble_quail", 1065317953u, 1065317953u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"tahr", 548959809u, 3301144129u, 655324737u, 0u, 160.50000f, 127.73150f, 60.00000f, 0.00000f, 23u},
 {"taruca", 2674882113u, 2674882113u, 2245490241u, 0u, 78.00000f, 139.44712f, 50.00000f, 0.00000f, 23u},
 {"tibetan_fox", 818181697u, 818181697u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"tufted_duck", 1334539841u, 2093839937u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"tundra_bean_goose", 1846965825u, 1846965825u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"vicuna", 3258545729u, 3258545729u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"warthog", 2316793409u, 2876012097u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"water_buffalo", 1175746113u, 3972101697u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"western_capercaillie", 705656385u, 1690269249u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"western_mountain_coati", 818181697u, 818181697u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"whitetail_deer", 1593603649u, 3576329793u, 3301144129u, 0u, 105.50000f, 469.93950f, 65.00000f, 0.00000f, 23u},
 {"wild_boar", 2409133633u, 1908962881u, 4066866753u, 0u, 251.00000f, 170.00000f, 179.00000f, 0.00000f, 23u},
 {"wild_haggis", 0u, 0u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 0u},
 {"wild_hog", 0u, 0u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 0u},
 {"wild_turkey", 1264088641u, 1264088641u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"wild_yak", 348091969u, 348091969u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"willow_ptarmigan", 1014855233u, 763917889u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"wood_bison", 818181697u, 818181697u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"wood_duck", 305493569u, 348616257u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"woodland_caribou", 1534359105u, 1534359105u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"woolly_hare", 1332442689u, 1332442689u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
};
#define COTW_RESERVE_COUNT (sizeof(cotw_reserves)/sizeof(cotw_reserves[0]))
#define COTW_SPECIES_META_COUNT (sizeof(cotw_species_meta)/sizeof(cotw_species_meta[0]))
#endif
