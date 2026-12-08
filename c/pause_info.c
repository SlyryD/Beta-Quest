#include "pause_info.h"

#include "area_info.h"
#include "count_info.h"
#include "dungeon_info.h"
#include "event_info.h"
#include "gear_info.h"
#include "pause_menu.h"

extern uint32_t CFG_DUNGEON_INFO_ENABLE;
extern uint32_t CFG_WORLD_MAP_INFO_ENABLE;

void draw_pause_item_menu(z64_disp_buf_t* db) {
    pause_item_menu_t menu = pause_item_menu_active();

    if (menu == PAUSE_ITEM_MENU_NONE || z64_game.pause_ctxt.icon_item_24 == NULL) {
        return;
    }
    quest_items_sprite.buf = z64_game.pause_ctxt.icon_item_24;

    if (menu == PAUSE_ITEM_MENU_AREAS) {
        if (CFG_WORLD_MAP_INFO_ENABLE) {
            draw_area_info(db);
        }
    } else if (CFG_DUNGEON_INFO_ENABLE) {
        switch (menu) {
            case PAUSE_ITEM_MENU_DUNGEONS:
                draw_dungeon_info(db);
                break;
            case PAUSE_ITEM_MENU_COUNTS:
                draw_count_info(db);
                break;
            case PAUSE_ITEM_MENU_EVENTS:
                draw_event_info(db);
                break;
            case PAUSE_ITEM_MENU_GEAR:
                draw_gear_info(db);
                break;
            default:
                break;
        }
    }

    quest_items_sprite.buf = NULL;
}
