#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "../c/mq.h"

typedef char assert_ocarina_game_round_offset
    [offsetof(z64_file_t, ocarina_game_round_num) == 0x3F ? 1 : -1];
typedef char assert_master_quest_offset[offsetof(z64_file_t, master_quest) == 0x54 ? 1 : -1];

int main(void) {
    z64_file_t file;

    memset(&file, 0, sizeof(file));
    for (uint16_t round = 0; round <= UINT8_MAX; round++) {
        file.ocarina_game_round_num = round;
        assert(!mq_file_is_enabled(&file));
    }

    file.master_quest = MQ_SAVE_FLAG;
    for (uint16_t round = 0; round <= UINT8_MAX; round++) {
        file.ocarina_game_round_num = round;
        assert(mq_file_is_enabled(&file));
    }

    file.master_quest = 1;
    assert(!mq_file_is_enabled(&file));
    return 0;
}
