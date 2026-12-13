#ifndef PAUSE_MENU_H
#define PAUSE_MENU_H

#include <stdbool.h>
#include <stdint.h>

#include "gfx.h"
#include "z64.h"

typedef enum {
    PAUSE_ITEM_MENU_NONE,
    PAUSE_ITEM_MENU_DUNGEONS,
    PAUSE_ITEM_MENU_COUNTS,
    PAUSE_ITEM_MENU_AREAS,
    PAUSE_ITEM_MENU_EVENTS,
    PAUSE_ITEM_MENU_GEAR,
} pause_item_menu_t;

typedef enum {
    PAUSE_REWARD_LIGHT,
    PAUSE_REWARD_FOREST,
    PAUSE_REWARD_FIRE,
    PAUSE_REWARD_WATER,
    PAUSE_REWARD_SHADOW,
    PAUSE_REWARD_SPIRIT,
    PAUSE_REWARD_COUNT,
} pause_reward_t;

enum {
    PAUSE_MENU_BACKDROP_ALPHA = 0xD0,
    PAUSE_MENU_ACTIVE_ALPHA = 0xFF,
    PAUSE_MENU_DIM_ALPHA = 0x40,
    PAUSE_MENU_ZERO_COLOR = 0x77,
    PAUSE_MENU_ICON_SIZE = 14,
    PAUSE_MENU_LARGE_ICON_SIZE = 16,
};

extern const uint8_t pause_menu_reward_colors[PAUSE_REWARD_COUNT][3];

pause_item_menu_t pause_item_menu_active(void);

void pause_menu_begin(z64_disp_buf_t* db, int left, int top, int width, int height, uint8_t alpha);
void pause_menu_end(z64_disp_buf_t* db);
void pause_menu_format_value(char text[4], uint16_t value);
void pause_menu_format_fraction(char text[10], uint16_t current, uint16_t target, bool parenthesized);
int pause_menu_text_width(const char* text);
void pause_menu_draw_centered_value(uint16_t value, int column_left, int column_width, int top);
void pause_menu_draw_ammo_digits(z64_disp_buf_t* db, uint8_t value, int ones_left, int top,
                                 uint8_t red, uint8_t green, uint8_t blue);
void pause_menu_draw_loaded_ammo_digits(z64_disp_buf_t* db, uint8_t value, int ones_left, int top,
                                        uint8_t red, uint8_t green, uint8_t blue);
void pause_menu_draw_sprite(z64_disp_buf_t* db, sprite_t* sprite, int tile, int left, int top, int width, int height,
                            bool active, uint8_t red, uint8_t green, uint8_t blue);
// Draws tile zero from a texture already loaded with sprite_load.
void pause_menu_draw_loaded_sprite(z64_disp_buf_t* db, sprite_t* sprite, int left, int top, int width, int height,
                                   bool active, uint8_t red, uint8_t green, uint8_t blue);

#endif
