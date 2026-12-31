#include "m2c_prelude.h"

typedef struct {
    u8 unknown_000[0x400];
    s16 *first;
    s16 *time_limit;
    s16 *second;
    s32 row_count;
    s32 unknown_410;
    s32 unknown_414;
    s16 time_limit_index;
} OptionMenu;

typedef struct {
    s16 first;
    s16 second;
    s16 time_limit;
} GameOptions;

typedef struct {
    u8 unknown_00000[0x2B12A];
    u8 unlocked[3];
} SaveData;

extern OptionMenu *g_mode_reset_word_00428500;
extern GameOptions D_00496098[];
extern SaveData D_0046A680;

void func_002E84B0(void)
{
    OptionMenu *menu = g_mode_reset_word_00428500;
    GameOptions *options = D_00496098;
    void *save;
    s16 limit = options->time_limit;
    s32 count;

    if (limit == 60) {
        menu->time_limit_index = 0;
    } else if (limit == 90) {
        menu->time_limit_index = 1;
    } else if (limit == 120) {
        menu->time_limit_index = 2;
    } else if (limit == 180) {
        menu->time_limit_index = 3;
    } else {
        menu->time_limit_index = 4;
    }
    menu->first = &options->first;
    menu->time_limit = &menu->time_limit_index;
    menu->second = &options->second;
    save = &D_0046A680;
    count = 5;
    if (((SaveData *)save)->unlocked[0] > 0) {
        count = 6;
        if (((SaveData *)save)->unlocked[1] > 0) {
            count = 7;
            if (((SaveData *)save)->unlocked[2] > 0) {
                count = 8;
            }
        }
    }
    menu->row_count = count;
    menu->unknown_410 = 5;
    menu->unknown_414 = 5;
}
