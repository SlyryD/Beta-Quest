#include "pause_menu.h"

#include "text.h"

#define PAUSE_ITEM 0

const uint8_t pause_menu_reward_colors[PAUSE_REWARD_COUNT][3] = {
    [PAUSE_REWARD_LIGHT] = { 0xFF, 0xF4, 0x9B },
    [PAUSE_REWARD_FOREST] = { 0x4F, 0xE5, 0x7A },
    [PAUSE_REWARD_FIRE] = { 0xFF, 0x64, 0x4D },
    [PAUSE_REWARD_WATER] = { 0x55, 0xBA, 0xFF },
    [PAUSE_REWARD_SHADOW] = { 0xC7, 0x7C, 0xFF },
    [PAUSE_REWARD_SPIRIT] = { 0xFF, 0xA9, 0x4F },
};

pause_item_menu_t pause_item_menu_active(void) {
    static pause_item_menu_t last_menu = PAUSE_ITEM_MENU_DUNGEONS;

    if (z64_game.pause_ctxt.state != 6 || z64_game.pause_ctxt.screen_idx != PAUSE_ITEM ||
        z64_game.pause_ctxt.changing || !z64_ctxt.input[0].raw.pad.a) {
        last_menu = PAUSE_ITEM_MENU_DUNGEONS;
        return PAUSE_ITEM_MENU_NONE;
    }

    bool left = z64_ctxt.input[0].raw.pad.dl;
    bool right = z64_ctxt.input[0].raw.pad.dr;
    bool up = z64_ctxt.input[0].raw.pad.du;
    bool down = z64_ctxt.input[0].raw.pad.dd;
    uint8_t direction_count = left + right + up + down;

    if (direction_count == 1) {
        if (left) {
            last_menu = PAUSE_ITEM_MENU_COUNTS;
        } else if (right) {
            last_menu = PAUSE_ITEM_MENU_AREAS;
        } else if (up) {
            last_menu = PAUSE_ITEM_MENU_EVENTS;
        } else {
            last_menu = PAUSE_ITEM_MENU_GEAR;
        }
    } else if (direction_count == 0) {
        last_menu = PAUSE_ITEM_MENU_DUNGEONS;
    }

    return last_menu;
}

void pause_menu_begin(z64_disp_buf_t* db, int left, int top, int width, int height, uint8_t alpha) {
    db->p = db->buf;
    gSPDisplayList(db->p++, &setup_db);

    gDPSetCombineMode(db->p++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetPrimColor(db->p++, 0, 0, 0, 0, 0, alpha);
    gSPTextureRectangle(db->p++, left << 2, top << 2, (left + width) << 2, (top + height) << 2, 0, 0, 0, 1 << 10,
                        1 << 10);

    gDPPipeSync(db->p++);
    gDPSetCombineMode(db->p++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gDPSetPrimColor(db->p++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
}

void pause_menu_end(z64_disp_buf_t* db) {
    gDPPipeSync(db->p++);
    gDPSetPrimColor(db->p++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    text_flush(db);
    gDPFullSync(db->p++);
    gSPEndDisplayList(db->p++);
}

void pause_menu_format_value(char text[4], uint16_t value) {
    if (value >= 100) {
        text[0] = '0' + (value / 100) % 10;
        text[1] = '0' + (value / 10) % 10;
        text[2] = '0' + value % 10;
        text[3] = '\0';
    } else if (value >= 10) {
        text[0] = '0' + value / 10;
        text[1] = '0' + value % 10;
        text[2] = '\0';
    } else {
        text[0] = '0' + value;
        text[1] = '\0';
    }
}

void pause_menu_format_fraction(char text[10], uint16_t current, uint16_t target, bool parenthesized) {
    char current_text[4];
    char target_text[4];
    int position = 0;

    pause_menu_format_value(current_text, current);
    pause_menu_format_value(target_text, target);
    if (parenthesized) {
        text[position++] = '(';
    }
    for (int i = 0; current_text[i] != '\0'; i++) {
        text[position++] = current_text[i];
    }
    text[position++] = '/';
    for (int i = 0; target_text[i] != '\0'; i++) {
        text[position++] = target_text[i];
    }
    if (parenthesized) {
        text[position++] = ')';
    }
    text[position] = '\0';
}

int pause_menu_text_width(const char* text) {
    int length = 0;
    while (text[length] != '\0') {
        length++;
    }
    return length * font_sprite.tile_w;
}

void pause_menu_draw_centered_value(uint16_t value, int column_left, int column_width, int top) {
    char text[4];

    pause_menu_format_value(text, value);
    text_print(text, column_left + (column_width - pause_menu_text_width(text)) / 2, top);
}

void pause_menu_draw_ammo_digits(z64_disp_buf_t* db, uint8_t value, int ones_left, int top,
                                 uint8_t red, uint8_t green, uint8_t blue) {
    gDPPipeSync(db->p++);
    gDPSetCombineMode(db->p++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gDPSetPrimColor(db->p++, 0, 0, red, green, blue, PAUSE_MENU_ACTIVE_ALPHA);

    if (value >= 10) {
        sprite_load(db, &item_digit_sprite, (value / 10) % 10, 1);
        sprite_draw(db, &item_digit_sprite, 0, ones_left - 6, top, 8, 8);
    }

    sprite_load(db, &item_digit_sprite, value % 10, 1);
    sprite_draw(db, &item_digit_sprite, 0, ones_left, top, 8, 8);
}

void pause_menu_draw_loaded_ammo_digits(z64_disp_buf_t* db, uint8_t value, int ones_left, int top,
                                        uint8_t red, uint8_t green, uint8_t blue) {
    gDPPipeSync(db->p++);
    gDPSetCombineMode(db->p++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gDPSetPrimColor(db->p++, 0, 0, red, green, blue, PAUSE_MENU_ACTIVE_ALPHA);

    if (value >= 10) {
        sprite_draw(db, &item_digit_sprite, (value / 10) % 10, ones_left - 6, top, 8, 8);
    }
    sprite_draw(db, &item_digit_sprite, value % 10, ones_left, top, 8, 8);
}

static void set_sprite_color(z64_disp_buf_t* db, bool active, uint8_t red, uint8_t green, uint8_t blue) {
    gDPPipeSync(db->p++);
    gDPSetCombineMode(db->p++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gDPSetPrimColor(db->p++, 0, 0, red, green, blue,
                    active ? PAUSE_MENU_ACTIVE_ALPHA : PAUSE_MENU_DIM_ALPHA);
}

void pause_menu_draw_sprite(z64_disp_buf_t* db, sprite_t* sprite, int tile, int left, int top, int width, int height,
                            bool active, uint8_t red, uint8_t green, uint8_t blue) {
    set_sprite_color(db, active, red, green, blue);
    sprite_load(db, sprite, tile, 1);
    sprite_draw(db, sprite, 0, left, top, width, height);
}

void pause_menu_draw_loaded_sprite(z64_disp_buf_t* db, sprite_t* sprite, int left, int top, int width, int height,
                                   bool active, uint8_t red, uint8_t green, uint8_t blue) {
    set_sprite_color(db, active, red, green, blue);
    sprite_draw(db, sprite, 0, left, top, width, height);
}
