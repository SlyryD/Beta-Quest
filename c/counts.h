#ifndef COUNTS_H
#define COUNTS_H

#include <stdbool.h>
#include <stdint.h>

#define BOSS_DOOR_SWITCH_FLAG 0x14

typedef enum {
    SCENE_DEKU_TREE = 0x00,
    SCENE_DODONGOS_CAVERN = 0x01,
    SCENE_JABU_JABU = 0x02,
    SCENE_FOREST_TEMPLE = 0x03,
    SCENE_FIRE_TEMPLE = 0x04,
    SCENE_WATER_TEMPLE = 0x05,
    SCENE_SPIRIT_TEMPLE = 0x06,
    SCENE_SHADOW_TEMPLE = 0x07,
    SCENE_BOTTOM_OF_THE_WELL = 0x08,
    SCENE_ICE_CAVERN = 0x09,
    SCENE_GANONS_TOWER = 0x0A,
    SCENE_GERUDO_TRAINING_GROUND = 0x0B,
    SCENE_THIEVES_HIDEOUT = 0x0C,
    SCENE_INSIDE_GANONS_CASTLE = 0x0D,
    SCENE_GANONS_TOWER_COLLAPSE = 0x0E,
    SCENE_GANONS_CASTLE_COLLAPSE = 0x0F,
    SCENE_TREASURE_BOX_SHOP = 0x10,
    SCENE_GOHMA = 0x11,
    SCENE_KING_DODONGO = 0x12,
    SCENE_BARINADE = 0x13,
    SCENE_PHANTOM_GANON = 0x14,
    SCENE_VOLVAGIA = 0x15,
    SCENE_MORPHA = 0x16,
    SCENE_TWINROVA = 0x17,
    SCENE_BONGO_BONGO = 0x18,
    SCENE_GANONDORF = 0x19,
    SCENE_MIDOS_HOUSE = 0x28,
    SCENE_LINKS_HOUSE = 0x34,
    SCENE_DOG_LADY_HOUSE = 0x35,
    SCENE_IMPAS_HOUSE = 0x37,
    SCENE_LAKESIDE_LABORATORY = 0x38,
    SCENE_GROTTOS = 0x3E,
    SCENE_REDEAD_GRAVE = 0x3F,
    SCENE_SHOOTING_GALLERY = 0x42,
    SCENE_CUTSCENE_MAP = 0x47,
    SCENE_DAMPES_GRAVE_WINDMILL = 0x48,
    SCENE_FISHING_POND = 0x49,
    SCENE_BOMBCHU_BOWLING_ALLEY = 0x4B,
    SCENE_RANCH_HOUSE_SILO = 0x4C,
    SCENE_HOUSE_OF_SKULLTULA = 0x50,
    SCENE_KAKARIKO_VILLAGE = 0x52,
    SCENE_GRAVEYARD = 0x53,
    SCENE_ZORAS_RIVER = 0x54,
    SCENE_KOKIRI_FOREST = 0x55,
    SCENE_LAKE_HYLIA = 0x57,
    SCENE_ZORAS_DOMAIN = 0x58,
    SCENE_ZORAS_FOUNTAIN = 0x59,
    SCENE_GERUDO_VALLEY = 0x5A,
    SCENE_LOST_WOODS = 0x5B,
    SCENE_DESERT_COLOSSUS = 0x5C,
    SCENE_GERUDOS_FORTRESS = 0x5D,
    SCENE_HAUNTED_WASTELAND = 0x5E,
    SCENE_DEATH_MOUNTAIN_TRAIL = 0x60,
    SCENE_DEATH_MOUNTAIN_CRATER = 0x61,
    SCENE_GORON_CITY = 0x62,
    SCENE_LON_LON_RANCH = 0x63
} scene_t;

typedef enum {
    AREA_WASTELAND = 0x00,
    AREA_FORTRESS = 0x01,
    AREA_GERUDO_VALLEY = 0x02,
    AREA_LAKE_HYLIA = 0x03,
    AREA_LON_LON_RANCH = 0x04,
    AREA_MARKET = 0x05,
    AREA_HYRULE_FIELD = 0x06,
    AREA_DEATH_MOUNTAIN = 0x07,
    AREA_KAKARIKO = 0x08,
    AREA_LOST_WOODS = 0x09,
    AREA_KOKIRI_FOREST = 0x0A,
    AREA_ZORA = 0x0B,
    AREA_COUNT = 0x0C
} area_t;

typedef enum {
    TRIAL_LIGHT = 0,
    TRIAL_FIRE = 1,
    TRIAL_SPIRIT = 2,
    TRIAL_FOREST = 3,
    TRIAL_WATER = 4,
    TRIAL_SHADOW = 5,
    TRIAL_COUNT = 6
} trial_t;

typedef enum {
    GS_FLAGS_DEKU_TREE = 0x00,
    GS_FLAGS_DODONGOS_CAVERN = 0x01,
    GS_FLAGS_JABU_JABU = 0x02,
    GS_FLAGS_FOREST_TEMPLE = 0x03,
    GS_FLAGS_FIRE_TEMPLE = 0x04,
    GS_FLAGS_WATER_TEMPLE = 0x05,
    GS_FLAGS_SPIRIT_TEMPLE = 0x06,
    GS_FLAGS_SHADOW_TEMPLE = 0x07,
    GS_FLAGS_BOTTOM_OF_THE_WELL = 0x08,
    GS_FLAGS_ICE_CAVERN = 0x09,
    GS_FLAGS_HYRULE_FIELD = 0x0A,
    GS_FLAGS_LON_LON_RANCH = 0x0B,
    GS_FLAGS_KOKIRI_FOREST = 0x0C,
    GS_FLAGS_LOST_WOODS = 0x0D,
    GS_FLAGS_MARKET = 0x0E,
    GS_FLAGS_DEATH_MOUNTAIN = 0x0F,
    GS_FLAGS_KAKARIKO = 0x10,
    GS_FLAGS_ZORA = 0x11,
    GS_FLAGS_LAKE_HYLIA = 0x12,
    GS_FLAGS_GERUDO_VALLEY = 0x13,
    GS_FLAGS_FORTRESS = 0x14,
    GS_FLAGS_WASTELAND = 0x15
} gs_flags_index_t;

typedef enum {
    // Quest
    DCOUNT_TOKEN = 0x00,
    DCOUNT_HEART_PIECE = 0x01,
    // Dungeon
    DCOUNT_SMALL_KEY = 0x10,
} dungeon_count_t;

typedef enum {
    // Quest
    ACOUNT_TOKEN = 0x00,
    ACOUNT_HEART_PIECE = 0x01,
    ACOUNT_CHILD_TOKEN = 0x02,
    ACOUNT_ADULT_TOKEN = 0x03,
} area_count_t;

typedef enum {
    // Equipment
    GCOUNT_SWORD = 0x00,
    GCOUNT_SHIELD = 0x01,
    GCOUNT_TUNIC = 0x02,
    GCOUNT_BOOT = 0x03,
    // Quest
    GCOUNT_SONG = 0x10,
    GCOUNT_MEDALLION = 0x11,
    GCOUNT_STONE = 0x12,
    GCOUNT_TOKEN = 0x14,
    // Dungeon
    GCOUNT_BOSS_KEY = 0x20,
    GCOUNT_COMPASS = 0x21,
    GCOUNT_MAP = 0x22,
    // Inventory
    GCOUNT_ELEMENTAL_ARROW = 0x30,
    GCOUNT_FAIRY_SPELL = 0x31,
    GCOUNT_BOTTLE_SLOT = 0x32,
    GCOUNT_MAGIC_BEAN = 0x33,
    GCOUNT_MAGIC_BEANS_OBTAINED = 0x34,
    // Flags
    GCOUNT_CARPENTER = 0x40,
    // Items not present in menu (count stored in save context)
    GCOUNT_BEANS_PLANTED = 0x50,
    GCOUNT_TRAP = 0x51,
    GCOUNT_GOLD_RUPEE = 0x52,
    GCOUNT_SILVER_RUPEE_ROOMS = 0x53,
    GCOUNT_TRIAL_BEAMS = 0x54,
    GCOUNT_MIDOS_GREEN_RUPEE = 0x55,
    GCOUNT_COW = 0x57,
    GCOUNT_HEART = 0x58,
    GCOUNT_SOIL_SKULLTULA = 0x59,
    GCOUNT_FIRE_GORON = 0x5A,
    // Enemies
    GCOUNT_IRON_KNUCKLE = 0x60,
    GCOUNT_WHITE_WOLFOS = 0x61,
    GCOUNT_LIZALFOS = 0x62,
    GCOUNT_GIBDO = 0x63,
    GCOUNT_TENTACLE = 0x64,
    GCOUNT_STALFOS = 0x65,
    GCOUNT_DEAD_HANDS = 0x66,
    GCOUNT_FLARE_DANCER = 0x67,
    GCOUNT_SKULL_KID = 0x68
} global_count_t;

uint8_t get_tokens(gs_flags_index_t gs_flags_index);
uint8_t get_tokens_with_mask(gs_flags_index_t gs_flags_index, uint8_t mask);
uint8_t get_carpenters_freed(uint16_t event_flags);
uint8_t get_trial_beams_cleared(const uint16_t* event_chk_inf);
bool get_trial_beam_cleared(const uint16_t* event_chk_inf, trial_t trial);
bool count_scene_switch_set(uint8_t scene, uint8_t flag);
bool count_scene_chest_opened(uint8_t scene, uint8_t flag);
bool count_scene_collect_set(uint8_t scene, uint8_t flag);
bool count_event_check_set(uint8_t flag);
bool count_item_get_set(uint8_t flag);
uint8_t count_completed_objectives(uint8_t first, uint8_t count);
uint8_t get_magic_beans_obtained(void);
uint8_t get_global_count(uint8_t count_index);
uint8_t get_area_count(uint8_t area_index, uint8_t count_index);
bool area_count_available(uint8_t area_index, uint8_t count_index);
bool area_heart_piece_needs_pending(uint8_t area_index);
uint8_t get_current_area_index(void);
uint8_t get_fire_goron_total(void);
bool all_counts_nonzero(const uint8_t* counts, uint8_t count);

#endif
