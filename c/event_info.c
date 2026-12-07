#include "event_info.h"

#include <stdbool.h>

#include "bingo.h"
#include "count_tracker.h"
#include "counts.h"
#include "gfx.h"
#include "pause_menu.h"
#include "save.h"
#include "text.h"
#include "util.h"
#include "z64.h"

extern uint32_t CFG_DUNGEON_INFO_ENABLE;

static void draw_status_sprite(z64_disp_buf_t* db, sprite_t* sprite, int tile, int left, int top, int size,
                               bool complete, uint8_t red, uint8_t green, uint8_t blue) {
    pause_menu_draw_sprite(db, sprite, tile, left, top, size, size, complete, red, green, blue);
}

static void draw_event_skull(z64_disp_buf_t* db, int left, int top, uint8_t objective, uint8_t red, uint8_t green,
                             uint8_t blue) {
    draw_status_sprite(db, &linkhead_skull_sprite, 1, left, top, 14, count_objective_is_complete(objective), red,
                       green, blue);
}

static void draw_counted_skulls(z64_disp_buf_t* db, int left, int top, uint8_t count, uint8_t total) {
    for (uint8_t i = 0; i < total; i++) {
        draw_status_sprite(db, &linkhead_skull_sprite, 1, left + i * 16, top, 14, count > i,
                           0xFF, 0xFF, 0xFF);
    }
}

static void draw_progress(uint8_t current, uint8_t target, int left, int top) {
    char progress[] = "0/0";
    progress[0] += current;
    progress[2] += target;
    text_print(progress, left, top);
}

void draw_event_info(z64_disp_buf_t* db) {
    if (!CFG_DUNGEON_INFO_ENABLE || pause_item_menu_active() != PAUSE_ITEM_MENU_EVENTS) {
        return;
    }

    static const uint8_t trial_colors[][3] = {
        { 0xFF, 0xF4, 0x9B }, { 0x4F, 0xE5, 0x7A }, { 0xFF, 0x64, 0x4D },
        { 0x55, 0xBA, 0xFF }, { 0xFF, 0xA9, 0x4F }, { 0xC7, 0x7C, 0xFF },
    };
    int bg_left = 20;
    int bg_width = 264;
    int padding = 6;
    int row_height = 15;
    int row_count = z64_file.master_quest ? 13 : 14;
    int bg_height = padding * 2 + row_count * row_height;
    int bg_top = (Z64_SCREEN_HEIGHT - bg_height) / 2;
    int label_left = bg_left + padding;
    int objective_left = label_left + 60;
    int indicator_left = objective_left + 98;

    pause_menu_begin(db, bg_left, bg_top, bg_width, bg_height, 0xD0);
    int start_top = bg_top + padding;
    int top = start_top;

    text_print("Dodongo", label_left, top);
    text_print("Lizalfos", objective_left, top);
    for (uint8_t fight = 0; fight < 2; fight++) {
        draw_status_sprite(db, &linkhead_skull_sprite, 1, indicator_left + fight * 16, top, 14,
                           count_tracker_is_dodongo_lizalfos_fight_complete(fight), 0xFF, 0xFF, 0xFF);
    }

    top += row_height;
    text_print("Jabu", label_left, top);
    text_print("Big Octo", objective_left, top);
    draw_event_skull(db, indicator_left, top, OBJECTIVE_BIG_OCTO, 0xFF, 0xFF, 0xFF);

    top += row_height;
    text_print("Tentacles", objective_left, top);
    draw_counted_skulls(db, indicator_left, top, bingo_get_global_count(GCOUNT_TENTACLE), 3);

    top += row_height;
    text_print("Forest", label_left, top);
    text_print("Poes", objective_left, top);
    draw_event_skull(db, indicator_left, top, OBJECTIVE_POE_AMY, 0x4C, 0xFF, 0x69);
    draw_event_skull(db, indicator_left + 16, top, OBJECTIVE_POE_JOELLE, 0xFF, 0x64, 0x64);
    draw_event_skull(db, indicator_left + 32, top, OBJECTIVE_POE_BETH, 0x65, 0xA8, 0xFF);
    draw_event_skull(db, indicator_left + 48, top, OBJECTIVE_POE_MEG, 0xD0, 0x6A, 0xFF);

    top += row_height;
    text_print("Fire", label_left, top);
    text_print("Flare Dancer", objective_left, top);
    draw_counted_skulls(db, indicator_left, top, bingo_get_global_count(GCOUNT_FLARE_DANCER), 2);

    if (!z64_file.master_quest) {
        top += row_height;
        text_print("Gold Chest", objective_left, top);
        draw_status_sprite(db, &key_rupee_clock_sprite, 1, indicator_left, top + 1, 12,
                           count_objective_is_complete(OBJECTIVE_FIRE_GOLD_RUPEE), 0xFF, 0xD0, 0x30);
    }

    top += row_height;
    text_print("Gorons", objective_left, top);
    draw_progress(bingo_get_global_count(GCOUNT_FIRE_GORON), get_fire_goron_total(), indicator_left, top);

    top += row_height;
    text_print("Water", label_left, top);
    text_print("Dark Link", objective_left, top);
    draw_event_skull(db, indicator_left, top, OBJECTIVE_DARK_LINK, 0xFF, 0xFF, 0xFF);

    top += row_height;
    text_print("Spirit", label_left, top);
    text_print("Nabooru", objective_left, top);
    draw_event_skull(db, indicator_left, top, OBJECTIVE_NABOORU_KNUCKLE, 0xFF, 0xFF, 0xFF);

    top += row_height;
    text_print("Chu Chest", objective_left, top);
    draw_status_sprite(db, &items_sprite, 0x09, indicator_left, top, 14,
                       count_objective_is_complete(OBJECTIVE_SPIRIT_BOMBCHU_CHEST), 0xFF, 0xFF, 0xFF);

    top += row_height;
    text_print("Platform", objective_left, top);
    draw_status_sprite(db, &items_sprite, Z64_ITEM_MIRROR_SHIELD, indicator_left, top, 14,
                       count_objective_is_complete(OBJECTIVE_SPIRIT_PLATFORM), 0xFF, 0xFF, 0xFF);

    top += row_height;
    text_print("Rusty Switch", objective_left, top);
    draw_progress(count_tracker_get_spirit_rusty_switch_count(), z64_file.master_quest ? 4 : 2,
                  indicator_left, top);

    top += row_height;
    text_print("Ganon", label_left, top);
    text_print("Trials", objective_left, top);
    for (trial_t trial = TRIAL_LIGHT; trial < TRIAL_COUNT; trial++) {
        draw_status_sprite(db, &medals_sprite, trial, indicator_left + trial * 16, top, 14,
                           get_trial_beam_cleared(trial),
                           trial_colors[trial][0], trial_colors[trial][1], trial_colors[trial][2]);
    }
    sprite_load(db, &map_dungeon_entrance_sprite, 0, 1);
    for (trial_t trial = TRIAL_LIGHT; trial < TRIAL_COUNT; trial++) {
        if (count_objective_is_complete(OBJECTIVE_TRIAL_LIGHT_END + trial)) {
            sprite_draw(db, &map_dungeon_entrance_sprite, 0, indicator_left + trial * 16 + 7, top + 7, 8, 8);
        }
    }

    top += row_height;
    text_print("Sky", label_left, top);
    text_print("Temple", objective_left, top);
    draw_event_skull(db, indicator_left, top, OBJECTIVE_SKY_TEMPLE, 0xFF, 0xFF, 0xFF);

    pause_menu_end(db);
}
