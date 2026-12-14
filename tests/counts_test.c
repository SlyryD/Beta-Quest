#include <assert.h>
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>

#include "../c/counts.h"
#include "../c/z64.h"

#define TEST_MEMORY_START ((void*)0x80100000)
#define TEST_MEMORY_SIZE 0x00100000

int main() {
    void* memory =
        mmap(TEST_MEMORY_START, TEST_MEMORY_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    assert(memory == TEST_MEMORY_START);
    memset(memory, 0, TEST_MEMORY_SIZE);

    uint16_t event_chk_inf[14] = { 0 };
    uint8_t complete_counts[] = { 1, 3, 1, 9, 2 };
    uint8_t incomplete_counts[] = { 1, 3, 0, 9, 2 };

    assert(all_counts_nonzero(complete_counts, 5));
    assert(!all_counts_nonzero(incomplete_counts, 5));
    incomplete_counts[2] = 1;
    assert(all_counts_nonzero(incomplete_counts, 5));
    incomplete_counts[4] = 0;
    assert(!all_counts_nonzero(incomplete_counts, 5));

    assert(get_carpenters_freed(0x0000) == 0);
    assert(get_carpenters_freed(0x0001) == 1);
    assert(get_carpenters_freed(0x0003) == 2);
    assert(get_carpenters_freed(0x0007) == 3);
    assert(get_carpenters_freed(0x000F) == 4);
    assert(get_carpenters_freed(0x0010) == 0);
    assert(get_carpenters_freed(0x1110) == 0);
    assert(get_carpenters_freed(0xFFFF) == 4);

    assert(get_trial_beams_cleared(event_chk_inf) == 0);
    event_chk_inf[0xB] = (1 << 0xC) | (1 << 0xF) | (1 << 0xE);
    event_chk_inf[0xA] = 1 << 0xD;
    assert(get_trial_beams_cleared(event_chk_inf) == 4);
    event_chk_inf[0xB] |= (1 << 0xD) | (1 << 0xB);
    assert(get_trial_beams_cleared(event_chk_inf) == 6);

    static const uint8_t trial_beam_flags[] = { 0xBF, 0xBE, 0xAD, 0xBB, 0xBC, 0xBD };
    for (trial_t trial = TRIAL_LIGHT; trial < TRIAL_COUNT; trial++) {
        uint16_t single_trial_flags[14] = { 0 };
        uint8_t flag = trial_beam_flags[trial];
        single_trial_flags[flag >> 4] = 1 << (flag & 0xF);

        for (trial_t checked_trial = TRIAL_LIGHT; checked_trial < TRIAL_COUNT; checked_trial++) {
            assert(get_trial_beam_cleared(single_trial_flags, checked_trial) == (checked_trial == trial));
        }
    }
    assert(!get_trial_beam_cleared(event_chk_inf, TRIAL_COUNT));

    z64_file.gs_flags[GS_FLAGS_ZORA >> 2] = 0x00000800;
    assert(get_area_count(AREA_ZORA, ACOUNT_TOKEN) == 1);
    assert(get_area_count(AREA_ZORA, ACOUNT_CHILD_TOKEN) == 1);
    assert(get_area_count(AREA_ZORA, ACOUNT_ADULT_TOKEN) == 0);

    z64_file.gs_flags[GS_FLAGS_ZORA >> 2] = 0x0000F000;
    assert(get_area_count(AREA_ZORA, ACOUNT_CHILD_TOKEN) == 0);
    assert(get_area_count(AREA_ZORA, ACOUNT_ADULT_TOKEN) == 4);
    assert(area_count_available(AREA_ZORA, ACOUNT_HEART_PIECE));
    assert(!area_count_available(AREA_KOKIRI_FOREST, ACOUNT_HEART_PIECE));

    z64_game.scene_index = SCENE_LON_LON_RANCH;
    assert(get_current_area_index() == AREA_LON_LON_RANCH);
    z64_game.scene_index = SCENE_RANCH_HOUSE_SILO;
    assert(get_current_area_index() == AREA_LON_LON_RANCH);

    z64_game.scene_index = SCENE_GERUDOS_FORTRESS;
    assert(!area_heart_piece_needs_pending(AREA_FORTRESS));
    z64_game.scene_index = SCENE_LOST_WOODS;
    assert(area_heart_piece_needs_pending(AREA_LOST_WOODS));
    assert(!area_heart_piece_needs_pending(AREA_MARKET));
    z64_game.scene_index = SCENE_DOG_LADY_HOUSE;
    assert(area_heart_piece_needs_pending(AREA_MARKET));
    z64_game.scene_index = SCENE_TREASURE_BOX_SHOP;
    assert(!area_heart_piece_needs_pending(AREA_MARKET));
    z64_game.scene_index = SCENE_BOMBCHU_BOWLING_ALLEY;
    assert(!area_heart_piece_needs_pending(AREA_MARKET));

    z64_file.ammo[Z64_SLOT_BEANS] = 4;
    z64_file.scene_flags[SCENE_KOKIRI_FOREST].swch |= 1 << 0x09;
    assert(get_magic_beans_obtained() == 5);
    return 0;
}
