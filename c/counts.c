#include "counts.h"

#include "count_tracker.h"
#include "mq.h"
#include "save.h"
#include "util.h"
#include "z64.h"

uint32_t gGsFlagsMasks[] = { 0x000000FF, 0x0000FF00, 0x00FF0000, 0xFF000000 };
uint32_t gGsFlagsShifts[] = { 0, 8, 16, 24 };

typedef struct {
    uint8_t scene;
    uint8_t switch_flag;
} bean_flag_t;

static bean_flag_t bean_flags[] = {
    // clang-format off
    { SCENE_KOKIRI_FOREST, 0x09 },
    { SCENE_LOST_WOODS, 0x04 },
    { SCENE_LOST_WOODS, 0x12 },
    { SCENE_ZORAS_RIVER, 0x03 },
    { SCENE_GRAVEYARD, 0x03 },
    { SCENE_DEATH_MOUNTAIN_TRAIL, 0x06 },
    { SCENE_DEATH_MOUNTAIN_CRATER, 0x03 },
    { SCENE_LAKE_HYLIA, 0x01 },
    { SCENE_GERUDO_VALLEY, 0x03 },
    { SCENE_DESERT_COLOSSUS, 0x18 },
    // clang-format on
};

typedef enum {
    HS_FISHING = 0x02,
} high_scores_t;

typedef enum {
    HP_SOURCE_CHEST,
    HP_SOURCE_COLLECT,
    HP_SOURCE_HIGH_SCORE,
    HP_SOURCE_EVENT_CHECK,
    HP_SOURCE_ITEM_GET,
    HP_SOURCE_INFO_TABLE,
} hp_source_t;

typedef struct {
    uint8_t source;
    uint8_t index;
    uint16_t flag;
} hp_check_t;

#define HP_CHEST(scene, flag) { HP_SOURCE_CHEST, SCENE_##scene, flag }
#define HP_COLLECT(scene, flag) { HP_SOURCE_COLLECT, SCENE_##scene, flag }
#define HP_HIGH_SCORE(score, flag) { HP_SOURCE_HIGH_SCORE, HS_##score, flag }
#define HP_EVENT_CHECK(flag) { HP_SOURCE_EVENT_CHECK, 0, flag }
#define HP_ITEM_GET(flag) { HP_SOURCE_ITEM_GET, 0, flag }
#define HP_INFO_TABLE(flag) { HP_SOURCE_INFO_TABLE, 0, flag }

static const hp_check_t wasteland_hp_checks[] = {
    HP_COLLECT(DESERT_COLOSSUS, 0x0D),
};

static const hp_check_t fortress_hp_checks[] = {
    HP_CHEST(GERUDOS_FORTRESS, 0x00),
    HP_INFO_TABLE(0x190),
    HP_COLLECT(GERUDOS_FORTRESS, 0x01),
};

static const hp_check_t gerudo_valley_hp_checks[] = {
    HP_COLLECT(GERUDO_VALLEY, 0x02),
    HP_COLLECT(GERUDO_VALLEY, 0x01),
};

static const hp_check_t lake_hylia_hp_checks[] = {
    HP_HIGH_SCORE(FISHING, 0x400),
    HP_ITEM_GET(0x10),
    HP_COLLECT(LAKE_HYLIA, 0x1E),
};

static const hp_check_t lon_lon_ranch_hp_checks[] = {
    HP_COLLECT(RANCH_HOUSE_SILO, 0x01),
};

static const hp_check_t market_hp_checks[] = {
    HP_ITEM_GET(0x12),
    HP_INFO_TABLE(0x191),
    HP_CHEST(TREASURE_BOX_SHOP, 0x0A),
};

static const hp_check_t hyrule_field_hp_checks[] = {
    HP_COLLECT(GROTTOS, 0x01),
    HP_ITEM_GET(0x0B),
};

static const hp_check_t death_mountain_hp_checks[] = {
    HP_COLLECT(DEATH_MOUNTAIN_TRAIL, 0x1E),
    HP_COLLECT(DEATH_MOUNTAIN_CRATER, 0x08),
    HP_COLLECT(DEATH_MOUNTAIN_CRATER, 0x02),
    HP_COLLECT(GORON_CITY, 0x1F),
};

static const hp_check_t kakariko_hp_checks[] = {
    HP_COLLECT(IMPAS_HOUSE, 0x01),
    HP_COLLECT(DAMPES_GRAVE_WINDMILL, 0x01),
    HP_ITEM_GET(0x15),
    HP_EVENT_CHECK(0xDE),
    HP_CHEST(REDEAD_GRAVE, 0x00),
    HP_COLLECT(GRAVEYARD, 0x04),
    HP_ITEM_GET(0x1C),
    HP_COLLECT(DAMPES_GRAVE_WINDMILL, 0x07),
};

static const hp_check_t lost_woods_hp_checks[] = {
    HP_ITEM_GET(0x17),
    HP_ITEM_GET(0x16),
};

static const hp_check_t zora_hp_checks[] = {
    HP_EVENT_CHECK(0xD6),
    HP_EVENT_CHECK(0xD0),
    HP_COLLECT(ZORAS_RIVER, 0x04),
    HP_COLLECT(ZORAS_RIVER, 0x0B),
    HP_CHEST(ZORAS_DOMAIN, 0x00),
    HP_COLLECT(ZORAS_FOUNTAIN, 0x01),
    HP_COLLECT(ZORAS_FOUNTAIN, 0x14),
};

#undef HP_CHEST
#undef HP_COLLECT
#undef HP_HIGH_SCORE
#undef HP_EVENT_CHECK
#undef HP_ITEM_GET
#undef HP_INFO_TABLE

typedef struct {
    gs_flags_index_t gs_flags_index;
    uint8_t child_token_mask;
    uint8_t adult_token_mask;
    const hp_check_t* hp_checks;
    uint8_t hp_check_count;
} area_count_entry_t;

#define AREA_COUNTS(area, child_mask, adult_mask, hp_checks) \
    [AREA_##area] = { GS_FLAGS_##area, child_mask, adult_mask, hp_checks, array_size(hp_checks) }
#define AREA_COUNTS_WITHOUT_HPS(area, child_mask, adult_mask) \
    [AREA_##area] = { GS_FLAGS_##area, child_mask, adult_mask, 0, 0 }

static const area_count_entry_t area_counts[AREA_COUNT] = {
    AREA_COUNTS(WASTELAND, 0x01, 0x0E, wasteland_hp_checks),
    AREA_COUNTS(FORTRESS, 0x00, 0x03, fortress_hp_checks),
    AREA_COUNTS(GERUDO_VALLEY, 0x03, 0x0C, gerudo_valley_hp_checks),
    AREA_COUNTS(LAKE_HYLIA, 0x07, 0x18, lake_hylia_hp_checks),
    AREA_COUNTS(LON_LON_RANCH, 0x0F, 0x00, lon_lon_ranch_hp_checks),
    AREA_COUNTS(MARKET, 0x06, 0x01, market_hp_checks),
    AREA_COUNTS(HYRULE_FIELD, 0x03, 0x00, hyrule_field_hp_checks),
    AREA_COUNTS(DEATH_MOUNTAIN, 0x07, 0xF8, death_mountain_hp_checks),
    AREA_COUNTS(KAKARIKO, 0xBF, 0x40, kakariko_hp_checks),
    AREA_COUNTS(LOST_WOODS, 0x03, 0x0C, lost_woods_hp_checks),
    AREA_COUNTS_WITHOUT_HPS(KOKIRI_FOREST, 0x03, 0x04),
    AREA_COUNTS(ZORA, 0x0F, 0xF0, zora_hp_checks),
};

#undef AREA_COUNTS
#undef AREA_COUNTS_WITHOUT_HPS

// gs_flags at 8011B46C
#define GET_GS_FLAGS(gs_flags_index)                                                     \
    ((z64_file.gs_flags[(gs_flags_index) >> 2] & gGsFlagsMasks[(gs_flags_index) & 3]) >> \
     gGsFlagsShifts[(gs_flags_index) & 3])

uint8_t get_tokens(gs_flags_index_t gs_flags_index) {
    return get_tokens_with_mask(gs_flags_index, 0xFF);
}

uint8_t get_tokens_with_mask(gs_flags_index_t gs_flags_index, uint8_t mask) {
    uint8_t tokens = 0;
    int32_t token_flags = GET_GS_FLAGS(gs_flags_index) & mask;
    while (token_flags) {
        tokens += token_flags & 1;
        token_flags >>= 1;
    }

    return tokens;
}

bool all_counts_nonzero(const uint8_t* counts, uint8_t count) {
    for (uint8_t i = 0; i < count; i++) {
        if (counts[i] == 0)
            return false;
    }
    return true;
}

uint8_t get_global_medallions() {
    return z64_file.light_medallion + z64_file.shadow_medallion + z64_file.spirit_medallion + z64_file.water_medallion +
           z64_file.fire_medallion + z64_file.forest_medallion;
}

uint8_t get_global_stones() {
    return z64_file.kokiris_emerald + z64_file.gorons_ruby + z64_file.zoras_sapphire;
}

static uint8_t get_beans_planted() {
    uint8_t count = 0;

    for (int i = 0; i < array_size(bean_flags); i++) {
        bean_flag_t* bean = &bean_flags[i];
        uint32_t switches = z64_file.scene_flags[bean->scene].swch;

        if (z64_game.scene_index == bean->scene) {
            switches |= z64_game.swch_flags | z64_game.temp_swch_flags;
        }
        count += !!(switches & (1 << bean->switch_flag));
    }

    return count;
}

uint8_t get_magic_beans_obtained(void) {
    return z64_file.ammo[Z64_SLOT_BEANS] + get_beans_planted();
}

bool count_scene_switch_set(uint8_t scene, uint8_t flag) {
    uint32_t switches = z64_file.scene_flags[scene].swch;

    if (z64_game.scene_index == scene) {
        switches |= z64_game.swch_flags | z64_game.temp_swch_flags;
    }

    return switches & (1 << flag);
}

bool count_scene_chest_opened(uint8_t scene, uint8_t flag) {
    uint32_t chest_flags = z64_file.scene_flags[scene].chest;

    if (z64_game.scene_index == scene) {
        chest_flags |= z64_game.chest_flags;
    }

    return !!(chest_flags & (1 << flag));
}

bool count_scene_collect_set(uint8_t scene, uint8_t flag) {
    uint32_t collect_flags = z64_file.scene_flags[scene].collect;

    if (z64_game.scene_index == scene) {
        collect_flags |= z64_game.collect_flags | z64_game.temp_collect_flags;
    }

    return collect_flags & (1 << flag);
}

bool count_event_check_set(uint8_t flag) {
    return z64_file.event_chk_inf[flag >> 4] & (1 << (flag & 0xF));
}

bool count_item_get_set(uint8_t flag) {
    return z64_file.item_get_inf[flag >> 4] & (1 << (flag & 0xF));
}

static bool has_hp_check(const hp_check_t* check) {
    switch (check->source) {
        case HP_SOURCE_CHEST:
            return count_scene_chest_opened(check->index, check->flag);
        case HP_SOURCE_COLLECT:
            return count_scene_collect_set(check->index, check->flag);
        case HP_SOURCE_HIGH_SCORE:
            return z64_file.high_scores[check->index] & check->flag;
        case HP_SOURCE_EVENT_CHECK:
            return count_event_check_set(check->flag);
        case HP_SOURCE_ITEM_GET:
            return count_item_get_set(check->flag);
        case HP_SOURCE_INFO_TABLE:
            return z64_file.inf_table[check->flag >> 4] & (1 << (check->flag & 0xF));
        default:
            return false;
    }
}

uint8_t get_area_count(uint8_t area_index, uint8_t count_index) {
    if (area_index >= AREA_COUNT) {
        return 0xFF;
    }

    const area_count_entry_t* area = &area_counts[area_index];
    switch (count_index) {
        case ACOUNT_TOKEN:
            return get_tokens(area->gs_flags_index);
        case ACOUNT_HEART_PIECE: {
            uint8_t count = 0;
            for (uint8_t i = 0; i < area->hp_check_count; i++) {
                count += has_hp_check(&area->hp_checks[i]);
            }
            return count;
        }
        case ACOUNT_CHILD_TOKEN:
            return get_tokens_with_mask(area->gs_flags_index, area->child_token_mask);
        case ACOUNT_ADULT_TOKEN:
            return get_tokens_with_mask(area->gs_flags_index, area->adult_token_mask);
        default:
            return 0xFF;
    }
}

bool area_count_available(uint8_t area_index, uint8_t count_index) {
    if (area_index >= AREA_COUNT) {
        return false;
    }
    if (count_index == ACOUNT_HEART_PIECE) {
        return area_counts[area_index].hp_check_count > 0;
    }
    return count_index == ACOUNT_TOKEN || count_index == ACOUNT_CHILD_TOKEN || count_index == ACOUNT_ADULT_TOKEN;
}

bool area_heart_piece_needs_pending(uint8_t area_index) {
    return (area_index == AREA_LOST_WOODS && z64_game.scene_index == SCENE_LOST_WOODS) ||
           (area_index == AREA_MARKET && z64_game.scene_index == SCENE_DOG_LADY_HOUSE);
}

uint8_t get_current_area_index(void) {
    switch (z64_game.scene_index) {
        case SCENE_DESERT_COLOSSUS:
        case SCENE_HAUNTED_WASTELAND:
            return AREA_WASTELAND;
        case SCENE_GERUDOS_FORTRESS:
            return AREA_FORTRESS;
        case SCENE_GERUDO_VALLEY:
            return AREA_GERUDO_VALLEY;
        case SCENE_LAKE_HYLIA:
        case SCENE_LAKESIDE_LABORATORY:
        case SCENE_FISHING_POND:
            return AREA_LAKE_HYLIA;
        case SCENE_RANCH_HOUSE_SILO:
        case SCENE_LON_LON_RANCH:
            return AREA_LON_LON_RANCH;
        case SCENE_DOG_LADY_HOUSE:
        case SCENE_SHOOTING_GALLERY:
        case SCENE_BOMBCHU_BOWLING_ALLEY:
        case SCENE_TREASURE_BOX_SHOP:
            return AREA_MARKET;
        case SCENE_GROTTOS:
            return AREA_HYRULE_FIELD;
        case SCENE_DEATH_MOUNTAIN_TRAIL:
        case SCENE_DEATH_MOUNTAIN_CRATER:
        case SCENE_GORON_CITY:
            return AREA_DEATH_MOUNTAIN;
        case SCENE_IMPAS_HOUSE:
        case SCENE_REDEAD_GRAVE:
        case SCENE_DAMPES_GRAVE_WINDMILL:
        case SCENE_HOUSE_OF_SKULLTULA:
        case SCENE_KAKARIKO_VILLAGE:
        case SCENE_GRAVEYARD:
            return AREA_KAKARIKO;
        case SCENE_LOST_WOODS:
            return AREA_LOST_WOODS;
        case SCENE_KOKIRI_FOREST:
            return AREA_KOKIRI_FOREST;
        case SCENE_ZORAS_RIVER:
        case SCENE_ZORAS_DOMAIN:
        case SCENE_ZORAS_FOUNTAIN:
            return AREA_ZORA;
        default:
            return 0xFF;
    }
}

uint8_t count_completed_objectives(uint8_t first, uint8_t count) {
    uint8_t completed = 0;

    for (uint8_t i = 0; i < count; i++) {
        completed += count_objective_is_complete(first + i);
    }

    return completed;
}

uint8_t get_carpenters_freed(uint16_t event_flags) {
    uint8_t count = 0;
    uint16_t carpenter_flags = event_flags & 0x000F;

    while (carpenter_flags) {
        count += carpenter_flags & 1;
        carpenter_flags >>= 1;
    }

    return count;
}

static const uint8_t trial_beam_flags[] = { 0xBF, 0xBE, 0xAD, 0xBB, 0xBC, 0xBD };

uint8_t get_trial_beams_cleared(const uint16_t* event_chk_inf) {
    uint8_t count = 0;

    for (int i = 0; i < array_size(trial_beam_flags); i++) {
        uint8_t flag = trial_beam_flags[i];
        count += !!(event_chk_inf[flag >> 4] & (1 << (flag & 0xF)));
    }

    return count;
}

bool get_trial_beam_cleared(const uint16_t* event_chk_inf, trial_t trial) {
    if (trial >= TRIAL_COUNT) {
        return false;
    }
    uint8_t flag = trial_beam_flags[trial];
    return event_chk_inf[flag >> 4] & (1 << (flag & 0xF));
}

static uint8_t get_fire_gorons_freed(void) {
    static const uint8_t vanilla_flags[] = { 0x21, 0x11, 0x0D, 0x2A, 0x2E, 0x26, 0x05, 0x09, 0x15 };
    static const uint8_t mq_flags[] = { 0x24, 0x04, 0x08, 0x14 };
    const uint8_t* flags = mq_is_enabled() ? mq_flags : vanilla_flags;
    uint8_t count = get_fire_goron_total();
    uint8_t freed = 0;

    for (uint8_t i = 0; i < count; i++) {
        freed += count_scene_switch_set(SCENE_FIRE_TEMPLE, flags[i]);
    }
    return freed;
}

uint8_t get_fire_goron_total(void) {
    return mq_is_enabled() ? 4 : 9;
}

uint8_t get_global_dungeon_items(uint8_t mask) {
    uint8_t count = 0;
    int dungeon_items_length = array_size(z64_file.dungeon_items);
    for (int i = 0; i < dungeon_items_length; i++) {
        if (z64_file.dungeon_items[i].items & mask) {
            count++;
        }
    }
    return count;
}

uint8_t get_global_count(uint8_t count_index) {
    switch (count_index) {
        case GCOUNT_SWORD: {
            return z64_file.kokiri_sword + z64_file.master_sword + z64_file.giants_knife + z64_file.broken_giants_knife;
        }
        case GCOUNT_SHIELD: {
            return z64_file.deku_shield + z64_file.hylian_shield + z64_file.mirror_shield;
        }
        case GCOUNT_TUNIC: {
            return z64_file.kokiri_tunic + z64_file.goron_tunic + z64_file.zora_tunic;
        }
        case GCOUNT_BOOT: {
            return z64_file.kokiri_boots + z64_file.iron_boots + z64_file.hover_boots;
        }
        case GCOUNT_SONG: {
            return z64_file.zeldas_lullaby + z64_file.eponas_song + z64_file.sarias_song + z64_file.suns_song +
                   z64_file.song_of_time + z64_file.song_of_storms + z64_file.minuet_of_forest +
                   z64_file.bolero_of_fire + z64_file.serenade_of_water + z64_file.requiem_of_spirit +
                   z64_file.nocturne_of_shadow + z64_file.prelude_of_light;
        }
        case GCOUNT_MEDALLION: {
            return get_global_medallions();
        }
        case GCOUNT_STONE: {
            return get_global_stones();
        }
        case GCOUNT_TOKEN: {
            return z64_file.gs_tokens;
        }
        case GCOUNT_BOSS_KEY: {
            return get_global_dungeon_items(0b001);
        }
        case GCOUNT_COMPASS: {
            return get_global_dungeon_items(0b010);
        }
        case GCOUNT_MAP: {
            return get_global_dungeon_items(0b100);
        }
        case GCOUNT_ELEMENTAL_ARROW: {
            return (z64_file.items[Z64_SLOT_FIRE_ARROW] == Z64_ITEM_FIRE_ARROW) +
                   (z64_file.items[Z64_SLOT_ICE_ARROW] == Z64_ITEM_ICE_ARROW) +
                   (z64_file.items[Z64_SLOT_LIGHT_ARROW] == Z64_ITEM_LIGHT_ARROW);
        }
        case GCOUNT_FAIRY_SPELL: {
            return (z64_file.items[Z64_SLOT_DINS_FIRE] == Z64_ITEM_DINS_FIRE) +
                   (z64_file.items[Z64_SLOT_FARORES_WIND] == Z64_ITEM_FARORES_WIND) +
                   (z64_file.items[Z64_SLOT_NAYRUS_LOVE] == Z64_ITEM_NAYRUS_LOVE);
        }
        case GCOUNT_BOTTLE_SLOT: {
            return (z64_file.items[Z64_SLOT_BOTTLE_1] != Z64_ITEM_NULL) +
                   (z64_file.items[Z64_SLOT_BOTTLE_2] != Z64_ITEM_NULL) +
                   (z64_file.items[Z64_SLOT_BOTTLE_3] != Z64_ITEM_NULL) +
                   (z64_file.items[Z64_SLOT_BOTTLE_4] != Z64_ITEM_NULL);
        }
        case GCOUNT_MAGIC_BEAN: {
            return z64_file.ammo[Z64_SLOT_BEANS];
        }
        case GCOUNT_MAGIC_BEANS_OBTAINED: {
            return get_magic_beans_obtained();
        }
        case GCOUNT_CARPENTER: {
            return get_carpenters_freed(z64_file.event_chk_inf[9]);
        }
        case GCOUNT_BEANS_PLANTED: {
            return get_beans_planted();
        }
        case GCOUNT_TRAP: {
            return extended_savectx.trap_count;
        }
        case GCOUNT_GOLD_RUPEE: {
            return extended_savectx.gold_rupee_count;
        }
        case GCOUNT_SILVER_RUPEE_ROOMS: {
            return count_tracker_get_silver_rooms_cleared();
        }
        case GCOUNT_TRIAL_BEAMS: {
            return get_trial_beams_cleared(z64_file.event_chk_inf);
        }
        case GCOUNT_MIDOS_GREEN_RUPEE: {
            return count_scene_chest_opened(SCENE_MIDOS_HOUSE, 0x02);
        }
        case GCOUNT_COW: {
            return count_completed_objectives(OBJECTIVE_COW_0, 16);
        }
        case GCOUNT_HEART: {
            return z64_file.energy_capacity / 0x10;
        }
        case GCOUNT_SOIL_SKULLTULA: {
            static const struct {
                gs_flags_index_t index;
                uint8_t mask;
            } soil_skulltulas[] = {
                { GS_FLAGS_KOKIRI_FOREST, 0x01 },
                { GS_FLAGS_LOST_WOODS, 0x01 },
                { GS_FLAGS_LOST_WOODS, 0x02 },
                { GS_FLAGS_KAKARIKO, 0x01 },
                { GS_FLAGS_DEATH_MOUNTAIN, 0x02 },
                { GS_FLAGS_DEATH_MOUNTAIN, 0x01 },
                { GS_FLAGS_LAKE_HYLIA, 0x01 },
                { GS_FLAGS_GERUDO_VALLEY, 0x01 },
                { GS_FLAGS_WASTELAND, 0x01 },
            };
            uint8_t count = 0;

            for (int i = 0; i < array_size(soil_skulltulas); i++) {
                count += get_tokens_with_mask(soil_skulltulas[i].index, soil_skulltulas[i].mask);
            }
            return count;
        }
        case GCOUNT_FIRE_GORON: {
            return get_fire_gorons_freed();
        }
        case GCOUNT_IRON_KNUCKLE:
        case GCOUNT_WHITE_WOLFOS:
        case GCOUNT_LIZALFOS:
        case GCOUNT_GIBDO:
        case GCOUNT_TENTACLE:
        case GCOUNT_STALFOS:
        case GCOUNT_DEAD_HANDS:
        case GCOUNT_FLARE_DANCER:
        case GCOUNT_SKULL_KID: {
            return count_tracker_get_enemy_count(count_index - GCOUNT_IRON_KNUCKLE);
        }
        default: {
            return 0xFF;
        }
    }
}
