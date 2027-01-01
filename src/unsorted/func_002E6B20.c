#include "m2c_prelude.h"

/* Advances the timer of the current step and starts the next one when its time limit is reached. */
typedef struct Work {
    u8 unknown_000[0x3A4];
    s32 step;
    u8 unknown_3A8[0xC];
    f32 time;
} Work;

extern u8 *g_mode_reset_word_00428500;
extern f32 D_0042803C;
extern void func_002E6870(void);

void func_002E6B20(void)
{
    Work *work = (Work *)g_mode_reset_word_00428500;
    f32 time;
    s32 step = work->step;
    f32 limits[7] = {0.0f, 0.0f, 25.0f, 0.0f, 0.0f, 0.0f, 0.0f};

    time = work->time;
    time += D_0042803C;
    if ((work->time = time) >= limits[step]) {
        work->time = 0.0f;
        func_002E6870();
    }
}
