#include "area_info.h"

#include <stdbool.h>

#include "bingo.h"
#include "counts.h"
#include "gfx.h"
#include "pause_menu.h"
#include "save.h"
#include "text.h"
#include "util.h"
#include "z64.h"

static const char area_names[AREA_COUNT][15] = {
    [AREA_WASTELAND] = "Wasteland Area",
    [AREA_FORTRESS] = "Fortress Area",
    [AREA_GERUDO_VALLEY] = "Gerudo Valley",
    [AREA_LAKE_HYLIA] = "Lake Hylia",
    [AREA_LON_LON_RANCH] = "Lon Lon Ranch",
    [AREA_MARKET] = "Market Area",
    [AREA_HYRULE_FIELD] = "Hyrule Field",
    [AREA_DEATH_MOUNTAIN] = "Death Mountain",
    [AREA_KAKARIKO] = "Kakariko Area",
    [AREA_LOST_WOODS] = "Lost Woods",
    [AREA_KOKIRI_FOREST] = "Kokiri Forest",
    [AREA_ZORA] = "Zora Area",
};

void draw_area_info(z64_disp_buf_t* db) {
    // Set up dimensions

    int icon_size = PAUSE_MENU_LARGE_ICON_SIZE;
    int padding = 1;
    int bg_width = padding + (14 * font_sprite.tile_w) + padding +
                   (2 * icon_size) + padding +
                   (5 * font_sprite.tile_w) + padding +
                   (3 * icon_size) + padding;
    int bg_height = padding + (AREA_COUNT * (icon_size + padding));
    int bg_left = (Z64_SCREEN_WIDTH - bg_width) / 2;
    int bg_top = (Z64_SCREEN_HEIGHT - bg_height) / 2;

    int name_left = bg_left + padding;
    int token_left = name_left + (14 * font_sprite.tile_w) + padding;
    int token_count_left = token_left + icon_size;
    int age_count_left = token_count_left + icon_size + padding;
    int hp_left = age_count_left + (5 * font_sprite.tile_w) + padding;
    int hp_count_left = hp_left + icon_size;
    int status_left = hp_count_left + icon_size;
    int start_top = bg_top + padding;

    pause_menu_begin(db, bg_left, bg_top, bg_width, bg_height, PAUSE_MENU_BACKDROP_ALPHA);

    // Draw area names

    for (int i = 0; i < AREA_COUNT; i++) {
        int top = start_top + ((icon_size + padding) * i) + 1;
        text_print(area_names[i], name_left, top);
    }

    // Draw skull sprite

    sprite_load(db, &quest_items_sprite, 11, 1);

    for (int i = 0; i < AREA_COUNT; i++) {
        int top = start_top + ((icon_size + padding) * i);
        sprite_draw(db, &quest_items_sprite, 0, token_left, top, icon_size, icon_size);
    }

    // Draw total token counts after the skull icons.

    for (int i = 0; i < AREA_COUNT; i++) {
        uint16_t tokens = bingo_get_area_count(i, ACOUNT_TOKEN);
        int top = start_top + ((icon_size + padding) * i) + 1;
        pause_menu_draw_centered_value(tokens, token_count_left, icon_size, top);
    }

    // Draw child and adult token counts.

    for (int i = 0; i < AREA_COUNT; i++) {
        uint16_t child_tokens = bingo_get_area_count(i, ACOUNT_CHILD_TOKEN);
        uint16_t adult_tokens = bingo_get_area_count(i, ACOUNT_ADULT_TOKEN);
        char count[10];
        int top = start_top + ((icon_size + padding) * i) + 1;

        pause_menu_format_fraction(count, child_tokens, adult_tokens, true);
        text_print(count, age_count_left, top);
    }

    // Draw hp sprite

    sprite_load(db, &quest_items_sprite, 13, 1);

    for (int i = 0; i < AREA_COUNT; i++) {
        if (!area_count_available(i, ACOUNT_HEART_PIECE)) {
            continue;
        }

        int top = start_top + ((icon_size + padding) * i);
        sprite_draw(db, &quest_items_sprite, 0, hp_left, top, icon_size, icon_size);
    }

    // Draw Heart Piece counts after their icons.

    for (int i = 0; i < AREA_COUNT; i++) {
        if (!area_count_available(i, ACOUNT_HEART_PIECE)) {
            continue;
        }

        uint8_t hps = bingo_get_area_count(i, ACOUNT_HEART_PIECE);
        int top = start_top + ((icon_size + padding) * i) + 1;
        pause_menu_draw_centered_value(hps, hp_count_left, icon_size, top);
    }

    // Draw binary regional Rupee chest indicators.

    sprite_load(db, &key_rupee_clock_sprite, 1, 1);

    for (int i = 0; i < AREA_COUNT; i++) {
        bingo_goal_t goal;
        uint8_t red;
        uint8_t green;
        uint8_t blue;

        if (i == AREA_WASTELAND) {
            goal = BINGO_GOAL_OPEN_50_RUPEE_CHEST_IN_WASTELAND;
            red = 0xFF;
            green = 0x5A;
            blue = 0xFF;
        } else if (i == AREA_KOKIRI_FOREST) {
            goal = BINGO_GOAL_OPEN_MIDO_S_GREEN_RUPEE_CHEST;
            red = 0xC8;
            green = 0xFF;
            blue = 0x64;
        } else {
            continue;
        }

        int top = start_top + ((icon_size + padding) * i);
        pause_menu_draw_loaded_sprite(db, &key_rupee_clock_sprite, status_left + 2, top + 2, 12, 12,
                                      bingo_goal_is_complete(goal), red, green, blue);
    }

    pause_menu_end(db);
}
