#include "gear_info.h"

#include "bingo.h"
#include "counts.h"
#include "gfx.h"
#include "pause_menu.h"
#include "text.h"
#include "z64.h"

extern uint32_t CFG_DUNGEON_INFO_ENABLE;

enum {
    GEAR_PANEL_TOP = 38,
    GEAR_CONTENT_TOP = GEAR_PANEL_TOP + 13,
    GEAR_ICON_SIZE = 14,
    GEAR_GRID_PITCH = 17,
};

static void draw_item(z64_disp_buf_t* db, int tile, int left, int top, bool owned) {
    pause_menu_draw_sprite(db, &items_sprite, tile, left, top, GEAR_ICON_SIZE, GEAR_ICON_SIZE,
                           owned, 0xFF, 0xFF, 0xFF);
}

static void draw_quest(z64_disp_buf_t* db, int tile, int left, int top, bool owned) {
    pause_menu_draw_sprite(db, &quest_items_sprite, tile, left, top, GEAR_ICON_SIZE, GEAR_ICON_SIZE,
                           owned, 0xFF, 0xFF, 0xFF);
}

static void draw_current_ammo(z64_disp_buf_t* db, uint8_t value, uint8_t capacity, int icon_left, int icon_top) {
    uint8_t red = 0xFF;
    uint8_t green = 0xFF;
    uint8_t blue = 0xFF;

    if (value == 0) {
        red = green = blue = 0x77;
    } else if (capacity > 0 && value == capacity) {
        red = 120;
        green = 255;
        blue = 0;
    }

    pause_menu_draw_ammo_digits(db, value, icon_left + 2, icon_top + 7, red, green, blue);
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
    if (capacity > 0) {
        draw_current_ammo(db, capacity, capacity, left, top);
    }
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
            draw_item(db, tile, 84 + column * GEAR_GRID_PITCH, GEAR_CONTENT_TOP + row * GEAR_GRID_PITCH,
                      bingo_item_owned(tile));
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
                                152 + column * GEAR_GRID_PITCH, GEAR_CONTENT_TOP + row * GEAR_GRID_PITCH);
        }
    }

    for (uint8_t i = 0; i < 4; i++) {
        draw_inventory_slot(db, Z64_SLOT_BOTTLE_1 + i, Z64_ITEM_BOTTLE,
                            152 + i * GEAR_GRID_PITCH, GEAR_CONTENT_TOP + 3 * GEAR_GRID_PITCH);
    }
    draw_inventory_slot(db, Z64_SLOT_CHILD_TRADE, Z64_ITEM_KEATON_MASK, 220,
                        GEAR_CONTENT_TOP + 3 * GEAR_GRID_PITCH);
    draw_inventory_slot(db, Z64_SLOT_ADULT_TRADE, Z64_ITEM_COJIRO, 237,
                        GEAR_CONTENT_TOP + 3 * GEAR_GRID_PITCH);

    uint8_t stick_capacity = capacity_for_level(bingo_get_capacity_level(Z64_ITEM_STICK), 10, 20, 30);
    uint8_t nut_capacity = capacity_for_level(bingo_get_capacity_level(Z64_ITEM_NUT), 20, 30, 40);
    uint8_t bomb_capacity = capacity_for_level(bingo_get_capacity_level(Z64_ITEM_BOMB), 20, 30, 40);
    uint8_t bow_capacity = capacity_for_level(bingo_get_capacity_level(Z64_ITEM_BOW), 30, 40, 50);
    uint8_t sling_capacity = capacity_for_level(bingo_get_capacity_level(Z64_ITEM_SLINGSHOT), 30, 40, 50);

    draw_current_ammo(db, bingo_get_ammo(Z64_SLOT_STICK), stick_capacity, 152, GEAR_CONTENT_TOP);
    draw_current_ammo(db, bingo_get_ammo(Z64_SLOT_NUT), nut_capacity, 169, GEAR_CONTENT_TOP);
    draw_current_ammo(db, bingo_get_ammo(Z64_SLOT_BOMB), bomb_capacity, 186, GEAR_CONTENT_TOP);
    draw_current_ammo(db, bingo_get_ammo(Z64_SLOT_BOW), bow_capacity, 203, GEAR_CONTENT_TOP);
    draw_current_ammo(db, bingo_get_ammo(Z64_SLOT_SLINGSHOT), sling_capacity, 152,
                      GEAR_CONTENT_TOP + GEAR_GRID_PITCH);
    draw_current_ammo(db, bingo_get_ammo(Z64_SLOT_BOMBCHU), 50, 186,
                      GEAR_CONTENT_TOP + GEAR_GRID_PITCH);
    draw_current_ammo(db, bingo_get_ammo(Z64_SLOT_BEANS), 10, 186,
                      GEAR_CONTENT_TOP + 2 * GEAR_GRID_PITCH);
}

static void draw_upgrade(z64_disp_buf_t* db, int first_tile, uint8_t level, int left, int top) {
    draw_item(db, first_tile + (level > 0 ? level - 1 : 0), left, top, level > 0);
}

static void draw_upgrades(z64_disp_buf_t* db) {
    uint8_t magic_level = bingo_get_magic_level();

    draw_upgrade(db, Z64_ITEM_GORONS_BRACELET, bingo_get_strength_level(), 161, GEAR_PANEL_TOP + 85);
    draw_upgrade(db, Z64_ITEM_SILVER_SCALE, bingo_get_scale_level(), 178, GEAR_PANEL_TOP + 85);
    draw_quest(db, magic_level >= 2 ? 19 : 18, 195, GEAR_PANEL_TOP + 85, magic_level > 0);
    draw_quest(db, 12, 212, GEAR_PANEL_TOP + 85, bingo_goal_is_complete(BINGO_GOAL_DOUBLE_DEFENSE));
    draw_quest(db, 9, 229, GEAR_PANEL_TOP + 85, bingo_goal_is_complete(BINGO_GOAL_STONE_OF_AGONY));

    draw_capacity(db, bingo_get_capacity_level(Z64_ITEM_BOW), Z64_ITEM_QUIVER_30, Z64_ITEM_QUIVER_50,
                  30, 40, 50, 161, GEAR_PANEL_TOP + 102);
    draw_capacity(db, bingo_get_capacity_level(Z64_ITEM_SLINGSHOT), Z64_ITEM_BULLET_BAG_30,
                  Z64_ITEM_BULLET_BAG_50, 30, 40, 50, 178, GEAR_PANEL_TOP + 102);
    draw_capacity(db, bingo_get_capacity_level(Z64_ITEM_BOMB), Z64_ITEM_BOMB_BAG_20, Z64_ITEM_BOMB_BAG_40,
                  20, 30, 40, 195, GEAR_PANEL_TOP + 102);
    draw_capacity(db, bingo_get_capacity_level(Z64_ITEM_STICK), Z64_ITEM_STICK, Z64_ITEM_STICK,
                  10, 20, 30, 212, GEAR_PANEL_TOP + 102);
    draw_capacity(db, bingo_get_capacity_level(Z64_ITEM_NUT), Z64_ITEM_NUT, Z64_ITEM_NUT,
                  20, 30, 40, 229, GEAR_PANEL_TOP + 102);
}

static void draw_count(z64_disp_buf_t* db, sprite_t* sprite, int tile, int left, int top, uint16_t value,
                       uint8_t red, uint8_t green, uint8_t blue) {
    char text[4];

    pause_menu_draw_sprite(db, sprite, tile, left, top, GEAR_ICON_SIZE, GEAR_ICON_SIZE,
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
    gDPSetPrimColor(db->p++, 0, 0, prim_red, prim_green, prim_blue, 0xFF);
    gDPSetEnvColor(db->p++, env_red, env_green, env_blue, 0xFF);
    sprite_load(db, sprite, tile, 1);
    sprite_draw(db, sprite, 0, left, top, GEAR_ICON_SIZE, GEAR_ICON_SIZE);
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

    draw_hud_count(db, &heart_sprite, 4, 92, GEAR_PANEL_TOP + 93, bingo_get_global_count(GCOUNT_HEART),
                   0xFF, 0x46, 0x32, 0x32, 0x28, 0x3C);
    draw_hud_count(db, &key_rupee_clock_sprite, 1, 92, GEAR_PANEL_TOP + 110,
                   bingo_get_goal_progress(BINGO_GOAL_N_500_RUPEES).current,
                   rupee_color[0], rupee_color[1], rupee_color[2], 0x00, 0x50, 0x00);
    draw_count(db, &quest_items_sprite, 11, 92, GEAR_PANEL_TOP + 128,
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
    static const uint8_t song_colors[][3] = {
        { 0xFF, 0xFF, 0xFF }, { 0xFF, 0xFF, 0xFF }, { 0xFF, 0xFF, 0xFF },
        { 0xFF, 0xFF, 0xFF }, { 0xFF, 0xFF, 0xFF }, { 0xFF, 0xFF, 0xFF },
        { 0x4F, 0xE5, 0x7A }, { 0xFF, 0x64, 0x4D }, { 0x55, 0xBA, 0xFF },
        { 0xFF, 0xA9, 0x4F }, { 0xC7, 0x7C, 0xFF }, { 0xFF, 0xF4, 0x9B },
    };

    for (uint8_t i = 0; i < 12; i++) {
        gDPPipeSync(db->p++);
        gDPSetPrimColor(db->p++, 0, 0, song_colors[i][0], song_colors[i][1], song_colors[i][2],
                        bingo_item_owned(song_items[i]) ? 0xFF : 0x40);
        sprite_load(db, &song_note_sprite, 0, 1);
        sprite_draw(db, &song_note_sprite, 0, 152 + (i % 6) * GEAR_GRID_PITCH,
                    GEAR_PANEL_TOP + 120 + (i / 6) * GEAR_GRID_PITCH, 9, 15);
    }
}

void draw_gear_info(z64_disp_buf_t* db) {
    if (!CFG_DUNGEON_INFO_ENABLE || pause_item_menu_active() != PAUSE_ITEM_MENU_GEAR) {
        return;
    }

    pause_menu_begin(db, 76, GEAR_PANEL_TOP, 183, 163, 0xD0);
    draw_equipment(db);
    draw_inventory(db);
    draw_upgrades(db);
    draw_counters(db);
    draw_songs(db);
    pause_menu_end(db);
}
