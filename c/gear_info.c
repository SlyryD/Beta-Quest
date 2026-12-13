#include "gear_info.h"

#include "bingo.h"
#include "counts.h"
#include "gfx.h"
#include "pause_menu.h"
#include "text.h"
#include "util.h"
#include "z64.h"

enum {
    GEAR_PANEL_LEFT = 76,
    GEAR_PANEL_TOP = 38,
    GEAR_PANEL_WIDTH = 183,
    GEAR_PANEL_HEIGHT = 163,
    GEAR_CONTENT_TOP = GEAR_PANEL_TOP + 13,
    GEAR_EQUIPMENT_LEFT = 84,
    GEAR_INVENTORY_LEFT = 152,
    GEAR_UPGRADE_LEFT = 161,
    GEAR_COUNTER_LEFT = 92,
    GEAR_UPGRADE_TOP = GEAR_PANEL_TOP + 85,
    GEAR_CAPACITY_TOP = GEAR_PANEL_TOP + 102,
    GEAR_SONG_TOP = GEAR_PANEL_TOP + 120,
    GEAR_HEART_TOP = GEAR_PANEL_TOP + 93,
    GEAR_RUPEE_TOP = GEAR_PANEL_TOP + 110,
    GEAR_TOKEN_TOP = GEAR_PANEL_TOP + 128,
    GEAR_GRID_PITCH = 17,
};

enum {
    QUEST_TILE_STONE_OF_AGONY = 9,
    QUEST_TILE_GOLD_SKULLTULA = 11,
    QUEST_TILE_DOUBLE_DEFENSE = 12,
    QUEST_TILE_MAGIC = 18,
    QUEST_TILE_DOUBLE_MAGIC = 19,
};

static void draw_icon(z64_disp_buf_t* db, sprite_t* sprite, int tile, int left, int top, bool owned) {
    pause_menu_draw_sprite(db, sprite, tile, left, top, PAUSE_MENU_ICON_SIZE, PAUSE_MENU_ICON_SIZE,
                           owned, 0xFF, 0xFF, 0xFF);
}

static void draw_item(z64_disp_buf_t* db, int tile, int left, int top, bool owned) {
    draw_icon(db, &items_sprite, tile, left, top, owned);
}

static void draw_quest(z64_disp_buf_t* db, int tile, int left, int top, bool owned) {
    draw_icon(db, &quest_items_sprite, tile, left, top, owned);
}

static void draw_current_ammo(z64_disp_buf_t* db, uint8_t value, uint8_t capacity, int icon_left, int icon_top) {
    uint8_t red = 0xFF;
    uint8_t green = 0xFF;
    uint8_t blue = 0xFF;

    if (value == 0) {
        red = green = blue = PAUSE_MENU_ZERO_COLOR;
    } else if (capacity > 0 && value == capacity) {
        red = 120;
        green = 255;
        blue = 0;
    }

    pause_menu_draw_loaded_ammo_digits(db, value, icon_left + 2, icon_top + 7, red, green, blue);
}

static uint8_t capacity_for_level(uint8_t level, uint8_t first, uint8_t second, uint8_t third) {
    if (level == 1) {
        return first;
    } else if (level == 2) {
        return second;
    } else if (level == 3) {
        return third;
    }
    return 0;
}

static void draw_capacity(z64_disp_buf_t* db, uint8_t level, int small_tile, int large_tile,
                          uint8_t first_capacity, uint8_t second_capacity, uint8_t third_capacity,
                          int left, int top) {
    uint8_t capacity = capacity_for_level(level, first_capacity, second_capacity, third_capacity);

    draw_item(db, level == 3 ? large_tile : small_tile, left, top, capacity > 0);
}

static void draw_inventory_slot(z64_disp_buf_t* db, uint8_t slot, uint8_t fallback, int left, int top) {
    uint8_t item = bingo_get_inventory_item(slot);
    bool owned = item != (uint8_t)Z64_ITEM_NULL;
    draw_item(db, owned ? item : fallback, left, top, owned);
}

static void draw_equipment(z64_disp_buf_t* db) {
    static const uint8_t tiles[4][3] = {
        { Z64_ITEM_KOKIRI_SWORD, Z64_ITEM_MASTER_SWORD, Z64_ITEM_BIGGORON_SWORD },
        { Z64_ITEM_DEKU_SHIELD, Z64_ITEM_HYLIAN_SHIELD, Z64_ITEM_MIRROR_SHIELD },
        { Z64_ITEM_KOKIRI_TUNIC, Z64_ITEM_GORON_TUNIC, Z64_ITEM_ZORA_TUNIC },
        { Z64_ITEM_KOKIRI_BOOTS, Z64_ITEM_IRON_BOOTS, Z64_ITEM_HOVER_BOOTS },
    };

    for (uint8_t row = 0; row < 4; row++) {
        for (uint8_t column = 0; column < 3; column++) {
            uint8_t tile = tiles[row][column];
            draw_item(db, tile, GEAR_EQUIPMENT_LEFT + column * GEAR_GRID_PITCH,
                      GEAR_CONTENT_TOP + row * GEAR_GRID_PITCH, bingo_item_owned(tile));
        }
    }
}

static void draw_inventory(z64_disp_buf_t* db) {
    static const uint8_t slots[3][6] = {
        { Z64_SLOT_STICK, Z64_SLOT_NUT, Z64_SLOT_BOMB, Z64_SLOT_BOW, Z64_SLOT_FIRE_ARROW,
          Z64_SLOT_DINS_FIRE },
        { Z64_SLOT_SLINGSHOT, Z64_SLOT_OCARINA, Z64_SLOT_BOMBCHU, Z64_SLOT_HOOKSHOT,
          Z64_SLOT_ICE_ARROW, Z64_SLOT_FARORES_WIND },
        { Z64_SLOT_BOOMERANG, Z64_SLOT_LENS, Z64_SLOT_BEANS, Z64_SLOT_HAMMER,
          Z64_SLOT_LIGHT_ARROW, Z64_SLOT_NAYRUS_LOVE },
    };
    static const uint8_t fallbacks[3][6] = {
        { Z64_ITEM_STICK, Z64_ITEM_NUT, Z64_ITEM_BOMB, Z64_ITEM_BOW, Z64_ITEM_FIRE_ARROW,
          Z64_ITEM_DINS_FIRE },
        { Z64_ITEM_SLINGSHOT, Z64_ITEM_FAIRY_OCARINA, Z64_ITEM_BOMBCHU, Z64_ITEM_HOOKSHOT,
          Z64_ITEM_ICE_ARROW, Z64_ITEM_FARORES_WIND },
        { Z64_ITEM_BOOMERANG, Z64_ITEM_LENS, Z64_ITEM_BEANS, Z64_ITEM_HAMMER,
          Z64_ITEM_LIGHT_ARROW, Z64_ITEM_NAYRUS_LOVE },
    };

    for (uint8_t row = 0; row < 3; row++) {
        for (uint8_t column = 0; column < 6; column++) {
            draw_inventory_slot(db, slots[row][column], fallbacks[row][column],
                                GEAR_INVENTORY_LEFT + column * GEAR_GRID_PITCH,
                                GEAR_CONTENT_TOP + row * GEAR_GRID_PITCH);
        }
    }

    for (uint8_t i = 0; i < 4; i++) {
        draw_inventory_slot(db, Z64_SLOT_BOTTLE_1 + i, Z64_ITEM_BOTTLE,
                            GEAR_INVENTORY_LEFT + i * GEAR_GRID_PITCH,
                            GEAR_CONTENT_TOP + 3 * GEAR_GRID_PITCH);
    }
    draw_inventory_slot(db, Z64_SLOT_CHILD_TRADE, Z64_ITEM_KEATON_MASK,
                        GEAR_INVENTORY_LEFT + 4 * GEAR_GRID_PITCH,
                        GEAR_CONTENT_TOP + 3 * GEAR_GRID_PITCH);
    draw_inventory_slot(db, Z64_SLOT_ADULT_TRADE, Z64_ITEM_COJIRO,
                        GEAR_INVENTORY_LEFT + 5 * GEAR_GRID_PITCH,
                        GEAR_CONTENT_TOP + 3 * GEAR_GRID_PITCH);

}

static void draw_upgrade(z64_disp_buf_t* db, int first_tile, uint8_t level, int left, int top) {
    draw_item(db, first_tile + (level > 0 ? level - 1 : 0), left, top, level > 0);
}

static void draw_upgrades(z64_disp_buf_t* db) {
    uint8_t magic_level = bingo_get_magic_level();

    draw_upgrade(db, Z64_ITEM_GORONS_BRACELET, bingo_get_strength_level(),
                 GEAR_UPGRADE_LEFT, GEAR_UPGRADE_TOP);
    draw_upgrade(db, Z64_ITEM_SILVER_SCALE, bingo_get_scale_level(),
                 GEAR_UPGRADE_LEFT + GEAR_GRID_PITCH, GEAR_UPGRADE_TOP);
    draw_quest(db, magic_level >= 2 ? QUEST_TILE_DOUBLE_MAGIC : QUEST_TILE_MAGIC,
               GEAR_UPGRADE_LEFT + 2 * GEAR_GRID_PITCH, GEAR_UPGRADE_TOP, magic_level > 0);
    draw_quest(db, QUEST_TILE_DOUBLE_DEFENSE, GEAR_UPGRADE_LEFT + 3 * GEAR_GRID_PITCH, GEAR_UPGRADE_TOP,
               bingo_goal_is_complete(BINGO_GOAL_DOUBLE_DEFENSE));
    draw_quest(db, QUEST_TILE_STONE_OF_AGONY, GEAR_UPGRADE_LEFT + 4 * GEAR_GRID_PITCH, GEAR_UPGRADE_TOP,
               bingo_goal_is_complete(BINGO_GOAL_STONE_OF_AGONY));

    draw_capacity(db, bingo_get_capacity_level(Z64_ITEM_BOW), Z64_ITEM_QUIVER_30, Z64_ITEM_QUIVER_50,
                  30, 40, 50, GEAR_UPGRADE_LEFT, GEAR_CAPACITY_TOP);
    draw_capacity(db, bingo_get_capacity_level(Z64_ITEM_SLINGSHOT), Z64_ITEM_BULLET_BAG_30,
                  Z64_ITEM_BULLET_BAG_50, 30, 40, 50,
                  GEAR_UPGRADE_LEFT + GEAR_GRID_PITCH, GEAR_CAPACITY_TOP);
    draw_capacity(db, bingo_get_capacity_level(Z64_ITEM_BOMB), Z64_ITEM_BOMB_BAG_20, Z64_ITEM_BOMB_BAG_40,
                  20, 30, 40, GEAR_UPGRADE_LEFT + 2 * GEAR_GRID_PITCH, GEAR_CAPACITY_TOP);
    draw_capacity(db, bingo_get_capacity_level(Z64_ITEM_STICK), Z64_ITEM_STICK, Z64_ITEM_STICK,
                  10, 20, 30, GEAR_UPGRADE_LEFT + 3 * GEAR_GRID_PITCH, GEAR_CAPACITY_TOP);
    draw_capacity(db, bingo_get_capacity_level(Z64_ITEM_NUT), Z64_ITEM_NUT, Z64_ITEM_NUT,
                  20, 30, 40, GEAR_UPGRADE_LEFT + 4 * GEAR_GRID_PITCH, GEAR_CAPACITY_TOP);
}

static void draw_count(z64_disp_buf_t* db, sprite_t* sprite, int tile, int left, int top, uint16_t value,
                       uint8_t red, uint8_t green, uint8_t blue) {
    char text[4];

    pause_menu_draw_sprite(db, sprite, tile, left, top, PAUSE_MENU_ICON_SIZE, PAUSE_MENU_ICON_SIZE,
                           true, red, green, blue);
    pause_menu_format_value(text, value);
    text_print(text, left + 16, top);
}

static void draw_hud_count(z64_disp_buf_t* db, sprite_t* sprite, int tile, int left, int top, uint16_t value,
                           uint8_t prim_red, uint8_t prim_green, uint8_t prim_blue,
                           uint8_t env_red, uint8_t env_green, uint8_t env_blue) {
    char text[4];

    gDPPipeSync(db->p++);
    gDPSetCombineLERP(db->p++, PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, TEXEL0, 0, PRIMITIVE, 0,
                      PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, TEXEL0, 0, PRIMITIVE, 0);
    gDPSetPrimColor(db->p++, 0, 0, prim_red, prim_green, prim_blue, PAUSE_MENU_ACTIVE_ALPHA);
    gDPSetEnvColor(db->p++, env_red, env_green, env_blue, PAUSE_MENU_ACTIVE_ALPHA);
    sprite_load(db, sprite, tile, 1);
    sprite_draw(db, sprite, 0, left, top, PAUSE_MENU_ICON_SIZE, PAUSE_MENU_ICON_SIZE);
    pause_menu_format_value(text, value);
    text_print(text, left + 16, top);
    gDPPipeSync(db->p++);
    gDPSetCombineMode(db->p++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
}

static void draw_counters(z64_disp_buf_t* db) {
    static const uint8_t rupee_colors[4][3] = {
        { 0xC8, 0xFF, 0x64 },
        { 0x82, 0x82, 0xFF },
        { 0xFF, 0x64, 0x64 },
        { 0xFF, 0x5A, 0xFF },
    };
    const uint8_t* rupee_color = rupee_colors[z64_file.wallet];

    draw_hud_count(db, &heart_sprite, 4, GEAR_COUNTER_LEFT, GEAR_HEART_TOP,
                   bingo_get_global_count(GCOUNT_HEART),
                   0xFF, 0x46, 0x32, 0x32, 0x28, 0x3C);
    draw_hud_count(db, &key_rupee_clock_sprite, 1, GEAR_COUNTER_LEFT, GEAR_RUPEE_TOP,
                   bingo_get_goal_progress(BINGO_GOAL_N_500_RUPEES).current,
                   rupee_color[0], rupee_color[1], rupee_color[2], 0x00, 0x50, 0x00);
    draw_count(db, &quest_items_sprite, QUEST_TILE_GOLD_SKULLTULA, GEAR_COUNTER_LEFT, GEAR_TOKEN_TOP,
               bingo_get_goal_progress(BINGO_GOAL_N_30_DIFFERENT_SKULLTULAS).current,
               0xFF, 0xFF, 0xFF);
}

static void draw_songs(z64_disp_buf_t* db) {
    static const uint8_t song_items[] = {
        Z64_ITEM_ZELDAS_LULLABY, Z64_ITEM_EPONAS_SONG, Z64_ITEM_SARIAS_SONG,
        Z64_ITEM_SUNS_SONG, Z64_ITEM_SONG_OF_TIME, Z64_ITEM_SONG_OF_STORMS,
        Z64_ITEM_MINUET, Z64_ITEM_BOLERO, Z64_ITEM_SERENADE,
        Z64_ITEM_REQUIEM, Z64_ITEM_NOCTURNE, Z64_ITEM_PRELUDE,
    };
    static const pause_reward_t warp_song_rewards[] = {
        PAUSE_REWARD_FOREST,
        PAUSE_REWARD_FIRE,
        PAUSE_REWARD_WATER,
        PAUSE_REWARD_SPIRIT,
        PAUSE_REWARD_SHADOW,
        PAUSE_REWARD_LIGHT,
    };

    sprite_load(db, &song_note_sprite, 0, 1);
    for (uint8_t i = 0; i < 12; i++) {
        const uint8_t* color = i < 6 ? 0 : pause_menu_reward_colors[warp_song_rewards[i - 6]];
        uint8_t red = color ? color[0] : 0xFF;
        uint8_t green = color ? color[1] : 0xFF;
        uint8_t blue = color ? color[2] : 0xFF;

        gDPPipeSync(db->p++);
        gDPSetPrimColor(db->p++, 0, 0, red, green, blue,
                        bingo_item_owned(song_items[i]) ? PAUSE_MENU_ACTIVE_ALPHA : PAUSE_MENU_DIM_ALPHA);
        sprite_draw(db, &song_note_sprite, 0, GEAR_INVENTORY_LEFT + (i % 6) * GEAR_GRID_PITCH,
                    GEAR_SONG_TOP + (i / 6) * GEAR_GRID_PITCH, 9, 15);
    }
}

static void draw_ammo(z64_disp_buf_t* db) {
    static const struct {
        uint8_t item;
        uint8_t slot;
        uint8_t first;
        uint8_t second;
        uint8_t third;
        int left;
        int top;
    } inventory_ammo[] = {
        { Z64_ITEM_STICK, Z64_SLOT_STICK, 10, 20, 30, GEAR_INVENTORY_LEFT, GEAR_CONTENT_TOP },
        { Z64_ITEM_NUT, Z64_SLOT_NUT, 20, 30, 40, GEAR_INVENTORY_LEFT + GEAR_GRID_PITCH, GEAR_CONTENT_TOP },
        { Z64_ITEM_BOMB, Z64_SLOT_BOMB, 20, 30, 40, GEAR_INVENTORY_LEFT + 2 * GEAR_GRID_PITCH, GEAR_CONTENT_TOP },
        { Z64_ITEM_BOW, Z64_SLOT_BOW, 30, 40, 50, GEAR_INVENTORY_LEFT + 3 * GEAR_GRID_PITCH, GEAR_CONTENT_TOP },
        { Z64_ITEM_SLINGSHOT, Z64_SLOT_SLINGSHOT, 30, 40, 50, GEAR_INVENTORY_LEFT,
          GEAR_CONTENT_TOP + GEAR_GRID_PITCH },
    };
    static const struct {
        uint8_t item;
        uint8_t first;
        uint8_t second;
        uint8_t third;
        int left;
    } capacities[] = {
        { Z64_ITEM_BOW, 30, 40, 50, GEAR_UPGRADE_LEFT },
        { Z64_ITEM_SLINGSHOT, 30, 40, 50, GEAR_UPGRADE_LEFT + GEAR_GRID_PITCH },
        { Z64_ITEM_BOMB, 20, 30, 40, GEAR_UPGRADE_LEFT + 2 * GEAR_GRID_PITCH },
        { Z64_ITEM_STICK, 10, 20, 30, GEAR_UPGRADE_LEFT + 3 * GEAR_GRID_PITCH },
        { Z64_ITEM_NUT, 20, 30, 40, GEAR_UPGRADE_LEFT + 4 * GEAR_GRID_PITCH },
    };

    sprite_load(db, &item_digit_sprite, 0, 10);
    for (int i = 0; i < array_size(inventory_ammo); i++) {
        uint8_t capacity = capacity_for_level(bingo_get_capacity_level(inventory_ammo[i].item),
                                             inventory_ammo[i].first, inventory_ammo[i].second,
                                             inventory_ammo[i].third);
        draw_current_ammo(db, bingo_get_ammo(inventory_ammo[i].slot), capacity,
                          inventory_ammo[i].left, inventory_ammo[i].top);
    }
    draw_current_ammo(db, bingo_get_ammo(Z64_SLOT_BOMBCHU), 50,
                      GEAR_INVENTORY_LEFT + 2 * GEAR_GRID_PITCH, GEAR_CONTENT_TOP + GEAR_GRID_PITCH);
    draw_current_ammo(db, bingo_get_ammo(Z64_SLOT_BEANS), 10,
                      GEAR_INVENTORY_LEFT + 2 * GEAR_GRID_PITCH, GEAR_CONTENT_TOP + 2 * GEAR_GRID_PITCH);

    for (int i = 0; i < array_size(capacities); i++) {
        uint8_t capacity = capacity_for_level(bingo_get_capacity_level(capacities[i].item),
                                             capacities[i].first, capacities[i].second, capacities[i].third);
        if (capacity > 0) {
            draw_current_ammo(db, capacity, capacity, capacities[i].left, GEAR_CAPACITY_TOP);
        }
    }
}

void draw_gear_info(z64_disp_buf_t* db) {
    pause_menu_begin(db, GEAR_PANEL_LEFT, GEAR_PANEL_TOP, GEAR_PANEL_WIDTH, GEAR_PANEL_HEIGHT,
                     PAUSE_MENU_BACKDROP_ALPHA);
    draw_equipment(db);
    draw_inventory(db);
    draw_upgrades(db);
    draw_counters(db);
    draw_songs(db);
    draw_ammo(db);
    pause_menu_end(db);
}
