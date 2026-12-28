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
};
static const COTWSpeciesMeta cotw_species_meta[] = {
 {"american_alligator", 3727062593u, 3727062593u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"american_mink", 1597470273u, 1597470273u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"antelope_jackrabbit", 4084627009u, 4084627009u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"axis_deer", 2458154561u, 2835248705u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"banteng", 1332442689u, 3815405121u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"barasingha", 3010885185u, 3010885185u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"beceite_ibex", 4084627009u, 2429318721u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"bengal_tiger", 3161224769u, 3161224769u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"bighorn_sheep", 1222014529u, 1222014529u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"black_bear", 1332442689u, 1332442689u, 2488563265u, 0u, 350.00000f, 26.00000f, 92.50000f, 0.00000f, 23u},
 {"black_caiman", 3813307969u, 3813307969u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"black_grouse", 1199928897u, 1690007105u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"blackbuck", 1423341121u, 3263985217u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"blacktail_deer", 1332442689u, 1332442689u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"blue_sheep", 4084627009u, 4084627009u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"blue_wildebeest", 3727062593u, 3212801601u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"bobcat", 4084627009u, 4084627009u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"canada_goose", 527922753u, 527922753u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"cape_buffalo", 3369498177u, 3369498177u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"capybara", 3658708545u, 3658708545u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"caribou", 1469150785u, 1469150785u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"chamois", 659912257u, 659912257u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"cinnamon_teal", 1264612929u, 3232790081u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"collared_peccary", 1332442689u, 1332442689u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"coyote", 3039983169u, 3039983169u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"desert_bighorn_sheep", 3828905537u, 2032170561u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"dusky_grouse", 3256972865u, 2742711873u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"eastern_cottontail_rabbit", 2875225665u, 2875225665u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"eastern_grey_kangaroo", 2855237185u, 2855237185u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"eastern_wild_turkey", 4084627009u, 4084627009u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"eu_bison", 1332442689u, 1332442689u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"eu_hare", 1937143361u, 1937143361u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"eu_rabbit", 3479926337u, 3479926337u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"eurasian_brown_bear", 2726524481u, 2726524481u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"eurasian_lynx", 4084627009u, 2270524993u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"eurasian_pine_marten", 4281824833u, 4281824833u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"eurasian_teal", 3727062593u, 2204268097u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"eurasian_wigeon", 2113828417u, 2204268097u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"eurasian_woodcock", 2270524993u, 2270524993u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"european_badger", 4195579457u, 4195579457u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"fallow_deer", 2727441985u, 729839169u, 48789057u, 0u, 120.50000f, 271.83300f, 40.00000f, 0.00000f, 23u},
 {"feral_goat", 2249225793u, 4172969537u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"feral_pig", 438007361u, 4000478785u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"ferruginous_duck", 3526194753u, 3526194753u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"gadwall", 2160096833u, 2674357825u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"gemsbok", 2678552129u, 2678552129u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"goldeneye", 2718529089u, 4241323585u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"gray_fox", 1711044161u, 1711044161u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"gray_wolf", 125138497u, 125138497u, 2863887937u, 0u, 85.00000f, 41.00000f, 45.00000f, 0.00000f, 23u},
 {"greater_grison", 503215681u, 503215681u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"gredos_ibex", 2541844033u, 1356625473u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"green_wing_teal", 2674357825u, 3212801601u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"greylag_goose", 3525146177u, 3525146177u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"grizzly_bear", 2541844033u, 1493333569u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"harlequin_duck", 752973377u, 1489139265u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"hazel_grouse", 1569158721u, 3566171713u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"hog_deer", 3148445249u, 2738058817u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"iberian_mouflon", 3534255681u, 2005497409u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"iberian_wolf", 1962374721u, 1962374721u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"jackrabbit", 4084627009u, 4084627009u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"jaguar", 4084627009u, 4084627009u, 1163425345u, 0u, 130.00000f, 47.00000f, 75.00000f, 0.00000f, 23u},
 {"javan_rusa", 3122361921u, 1690007105u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"lesser_kudu", 4084627009u, 3658708545u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"lion", 641496641u, 641496641u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"magpie_goose", 3152508481u, 3152508481u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"mallard", 480605761u, 1690007105u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"manitoban_elk", 1469150785u, 1469150785u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"mexican_bobcat", 2832627265u, 2832627265u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"moose", 1175746113u, 1304393281u, 2488563265u, 0u, 660.50000f, 238.07050f, 380.00000f, 0.00000f, 23u},
 {"mountain_goat", 2653320769u, 2653320769u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"mountain_hare", 1892972097u, 1892972097u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"mule_deer", 2763748929u, 2763748929u, 2488563265u, 0u, 220.50000f, 491.13250f, 90.00000f, 0.00000f, 23u},
 {"nilgai", 480605761u, 641496641u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"north_american_beaver", 1127904833u, 1127904833u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"northern_bobwhite_quail", 3562305089u, 2630186561u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"northern_pintail", 1272477249u, 1272477249u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"northern_red_muntjac", 3389486657u, 3389486657u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"ocelot", 1408857665u, 1408857665u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"pheasant", 1266185793u, 1019049537u, 1489401409u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 7u},
 {"plains_bison", 4128798273u, 4128798273u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"prong_horn", 2562881089u, 3748099649u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"puma", 1332442689u, 1332442689u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"raccoon", 1196783169u, 3666703937u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"raccoon_dog", 4128798273u, 4128798273u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"red_deer", 2380953153u, 452556353u, 2294707777u, 0u, 250.50000f, 259.15400f, 145.00000f, 0.00000f, 23u},
 {"red_fox", 3204740673u, 3204740673u, 2863887937u, 0u, 17.25000f, 17.25000f, 7.29000f, 0.00000f, 23u},
 {"red_grouse", 1579578945u, 36795969u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"reindeer", 1937143361u, 1937143361u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"rio_grande_turkey", 2832627265u, 2832627265u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"rock_ptarmigan", 3164436033u, 3791222337u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"rockymountain_elk", 1690007105u, 1690007105u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"roe_deer", 2380953153u, 1147696705u, 2488563265u, 0u, 39.00000f, 143.97750f, 23.50000f, 0.00000f, 23u},
 {"ronda_ibex", 1332442689u, 2003400257u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"roosevelt_elk", 3039983169u, 2541844033u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"saltwater_crocodile", 4084627009u, 4084627009u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"sambar", 4017321537u, 2832102977u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"scrub_hare", 3638720065u, 3638720065u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"siberian_musk_deer", 3036116545u, 3702879809u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"sidestriped_jackal", 2853664321u, 2853664321u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"sika_deer", 4289164865u, 4289164865u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"snow_goose", 283932225u, 283932225u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"snow_leopard", 1236694593u, 1236694593u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"south_american_tapir", 4076566081u, 4076566081u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"southeastern_ibex", 3479926337u, 4120737345u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"spectacled_bear", 3497817665u, 3497817665u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"springbok", 3122361921u, 3166533185u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"stubble_quail", 1155757633u, 1155757633u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"tahr", 123041345u, 1332442689u, 1163425345u, 0u, 160.50000f, 127.73150f, 60.00000f, 0.00000f, 23u},
 {"taruca", 1443395137u, 1443395137u, 0u, 0u, 78.00000f, 139.44750f, 50.00000f, 0.00000f, 3u},
 {"tibetan_fox", 480605761u, 480605761u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"tufted_duck", 1694201409u, 1444968001u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"tundra_bean_goose", 4241323585u, 4241323585u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"vicuna", 4084627009u, 4084627009u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"warthog", 3658708545u, 1309832769u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"water_buffalo", 1376613953u, 2674357825u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"western_capercaillie", 436434497u, 3233314369u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"western_mountain_coati", 661485121u, 661485121u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"whitetail_deer", 287798849u, 287798849u, 1332442689u, 0u, 105.50000f, 469.93950f, 65.00000f, 0.00000f, 23u},
 {"wild_boar", 464418369u, 2931390017u, 2863887937u, 0u, 251.00000f, 170.00000f, 179.00000f, 0.00000f, 23u},
 {"wild_turkey", 4084627009u, 4084627009u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"wild_yak", 548959809u, 548959809u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"willow_ptarmigan", 227178049u, 552957505u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"wood_bison", 480605761u, 480605761u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"wood_duck", 4084627009u, 4084627009u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"woodland_caribou", 1469150785u, 1469150785u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
 {"woolly_hare", 1690007105u, 1690007105u, 0u, 0u, 0.00000f, 0.00000f, 0.00000f, 0.00000f, 3u},
};
#define COTW_RESERVE_COUNT (sizeof(cotw_reserves)/sizeof(cotw_reserves[0]))
#define COTW_SPECIES_META_COUNT (sizeof(cotw_species_meta)/sizeof(cotw_species_meta[0]))
#endif
