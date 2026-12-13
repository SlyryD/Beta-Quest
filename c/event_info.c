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

typedef enum {
    EVENT_ROW_DODONGO,
    EVENT_ROW_JABU,
    EVENT_ROW_TENTACLES,
    EVENT_ROW_FOREST,
    EVENT_ROW_FLARE_DANCER,
    EVENT_ROW_GOLD_CHEST,
    EVENT_ROW_GORONS,
    EVENT_ROW_WATER,
    EVENT_ROW_NABOORU,
    EVENT_ROW_CHU_CHEST,
    EVENT_ROW_PLATFORM,
    EVENT_ROW_RUSTY_SWITCH,
    EVENT_ROW_TRIALS,
    EVENT_ROW_SKY,
    EVENT_ROW_COUNT,
} event_row_t;

static void draw_status_sprite(z64_disp_buf_t* db, sprite_t* sprite, int tile, int left, int top, int size,
                               bool complete, uint8_t red, uint8_t green, uint8_t blue) {
    pause_menu_draw_sprite(db, sprite, tile, left, top, size, size, complete, red, green, blue);
}

static void draw_event_skull(z64_disp_buf_t* db, int left, int top, uint8_t objective, uint8_t red, uint8_t green,
                             uint8_t blue) {
    draw_status_sprite(db, &linkhead_skull_sprite, 1, left, top, PAUSE_MENU_ICON_SIZE,
                       count_objective_is_complete(objective), red, green, blue);
}

static void draw_counted_skulls(z64_disp_buf_t* db, int left, int top, uint8_t count, uint8_t total) {
    for (uint8_t i = 0; i < total; i++) {
        draw_status_sprite(db, &linkhead_skull_sprite, 1, left + i * 16, top, PAUSE_MENU_ICON_SIZE, count > i,
                           0xFF, 0xFF, 0xFF);
    }
}

static void draw_progress(uint8_t current, uint8_t target, int left, int top) {
    char progress[10];

    pause_menu_format_fraction(progress, current, target, false);
    text_print(progress, left, top);
}

static int event_row_top(int start_top, int row_height, event_row_t row) {
    int visible_row = row;
    if (z64_file.master_quest && row > EVENT_ROW_GOLD_CHEST) {
        visible_row--;
    }
    return start_top + visible_row * row_height;
}

void draw_event_info(z64_disp_buf_t* db) {
    typedef struct {
        trial_t trial;
        pause_reward_t reward;
    } trial_indicator_t;
    static const trial_indicator_t trial_indicators[] = {
        { TRIAL_FOREST, PAUSE_REWARD_FOREST },
        { TRIAL_FIRE, PAUSE_REWARD_FIRE },
        { TRIAL_WATER, PAUSE_REWARD_WATER },
        { TRIAL_SPIRIT, PAUSE_REWARD_SPIRIT },
        { TRIAL_SHADOW, PAUSE_REWARD_SHADOW },
        { TRIAL_LIGHT, PAUSE_REWARD_LIGHT },
    };
    int bg_left = 20;
    int bg_width = 264;
    int padding = 6;
    int row_height = 15;
    int row_count = EVENT_ROW_COUNT - (z64_file.master_quest ? 1 : 0);
    int bg_height = padding * 2 + row_count * row_height;
    int bg_top = (Z64_SCREEN_HEIGHT - bg_height) / 2;
    int label_left = bg_left + padding;
    int objective_left = label_left + 60;
    int indicator_left = objective_left + 98;

    pause_menu_begin(db, bg_left, bg_top, bg_width, bg_height, PAUSE_MENU_BACKDROP_ALPHA);
    int start_top = bg_top + padding;
    int top = event_row_top(start_top, row_height, EVENT_ROW_DODONGO);

    text_print("Dodongo", label_left, top);
    text_print("Lizalfos", objective_left, top);
    for (uint8_t fight = 0; fight < 2; fight++) {
        draw_status_sprite(db, &linkhead_skull_sprite, 1, indicator_left + fight * 16, top, PAUSE_MENU_ICON_SIZE,
                           count_tracker_is_dodongo_lizalfos_fight_complete(fight), 0xFF, 0xFF, 0xFF);
    }

    top = event_row_top(start_top, row_height, EVENT_ROW_JABU);
    text_print("Jabu", label_left, top);
    text_print("Big Octo", objective_left, top);
    draw_event_skull(db, indicator_left, top, OBJECTIVE_BIG_OCTO, 0xFF, 0xFF, 0xFF);

    top = event_row_top(start_top, row_height, EVENT_ROW_TENTACLES);
    text_print("Tentacles", objective_left, top);
    draw_counted_skulls(db, indicator_left, top, bingo_get_global_count(GCOUNT_TENTACLE), 3);

    top = event_row_top(start_top, row_height, EVENT_ROW_FOREST);
    text_print("Forest", label_left, top);
    text_print("Poes", objective_left, top);
    draw_event_skull(db, indicator_left, top, OBJECTIVE_POE_AMY, 0x4C, 0xFF, 0x69);
    draw_event_skull(db, indicator_left + 16, top, OBJECTIVE_POE_JOELLE, 0xFF, 0x64, 0x64);
    draw_event_skull(db, indicator_left + 32, top, OBJECTIVE_POE_BETH, 0x65, 0xA8, 0xFF);
    draw_event_skull(db, indicator_left + 48, top, OBJECTIVE_POE_MEG, 0xD0, 0x6A, 0xFF);

    top = event_row_top(start_top, row_height, EVENT_ROW_FLARE_DANCER);
    text_print("Fire", label_left, top);
    text_print("Flare Dancer", objective_left, top);
    draw_counted_skulls(db, indicator_left, top, bingo_get_global_count(GCOUNT_FLARE_DANCER), 2);

    if (!z64_file.master_quest) {
        top = event_row_top(start_top, row_height, EVENT_ROW_GOLD_CHEST);
        text_print("Gold Chest", objective_left, top);
        draw_status_sprite(db, &key_rupee_clock_sprite, 1, indicator_left, top + 1, 12,
                           count_objective_is_complete(OBJECTIVE_FIRE_GOLD_RUPEE), 0xFF, 0xD0, 0x30);
    }

    top = event_row_top(start_top, row_height, EVENT_ROW_GORONS);
    text_print("Gorons", objective_left, top);
    draw_progress(bingo_get_global_count(GCOUNT_FIRE_GORON), get_fire_goron_total(), indicator_left, top);

    top = event_row_top(start_top, row_height, EVENT_ROW_WATER);
    text_print("Water", label_left, top);
    text_print("Dark Link", objective_left, top);
    draw_event_skull(db, indicator_left, top, OBJECTIVE_DARK_LINK, 0xFF, 0xFF, 0xFF);

    top = event_row_top(start_top, row_height, EVENT_ROW_NABOORU);
    text_print("Spirit", label_left, top);
    text_print("Nabooru", objective_left, top);
    draw_event_skull(db, indicator_left, top, OBJECTIVE_NABOORU_KNUCKLE, 0xFF, 0xFF, 0xFF);

    top = event_row_top(start_top, row_height, EVENT_ROW_CHU_CHEST);
    text_print("Chu Chest", objective_left, top);
    draw_status_sprite(db, &items_sprite, Z64_ITEM_BOMBCHU, indicator_left, top, PAUSE_MENU_ICON_SIZE,
                       count_objective_is_complete(OBJECTIVE_SPIRIT_BOMBCHU_CHEST), 0xFF, 0xFF, 0xFF);

    top = event_row_top(start_top, row_height, EVENT_ROW_PLATFORM);
    text_print("Platform", objective_left, top);
    draw_status_sprite(db, &items_sprite, Z64_ITEM_MIRROR_SHIELD, indicator_left, top, PAUSE_MENU_ICON_SIZE,
                       count_objective_is_complete(OBJECTIVE_SPIRIT_PLATFORM), 0xFF, 0xFF, 0xFF);

    top = event_row_top(start_top, row_height, EVENT_ROW_RUSTY_SWITCH);
    text_print("Rusty Switch", objective_left, top);
    draw_progress(count_tracker_get_spirit_rusty_switch_count(), z64_file.master_quest ? 4 : 2,
                  indicator_left, top);

    top = event_row_top(start_top, row_height, EVENT_ROW_TRIALS);
    text_print("Ganon", label_left, top);
    text_print("Trials", objective_left, top);
    for (int slot = 0; slot < array_size(trial_indicators); slot++) {
        const trial_indicator_t* indicator = &trial_indicators[slot];
        const uint8_t* color = pause_menu_reward_colors[indicator->reward];
        draw_status_sprite(db, &medals_sprite, slot, indicator_left + slot * 16, top, PAUSE_MENU_ICON_SIZE,
                           get_trial_beam_cleared(z64_file.event_chk_inf, indicator->trial),
                           color[0], color[1], color[2]);
    }
    sprite_load(db, &map_dungeon_entrance_sprite, 0, 1);
    for (int slot = 0; slot < array_size(trial_indicators); slot++) {
        trial_t trial = trial_indicators[slot].trial;
        if (count_objective_is_complete(OBJECTIVE_TRIAL_LIGHT_END + trial)) {
            sprite_draw(db, &map_dungeon_entrance_sprite, 0, indicator_left + slot * 16 + 7, top + 7, 8, 8);
        }
    }

    top = event_row_top(start_top, row_height, EVENT_ROW_SKY);
    text_print("Sky", label_left, top);
    text_print("Temple", objective_left, top);
    draw_event_skull(db, indicator_left, top, OBJECTIVE_SKY_TEMPLE, 0xFF, 0xFF, 0xFF);

    pause_menu_end(db);
}
