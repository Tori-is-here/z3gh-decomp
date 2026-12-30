#include "m2c_prelude.h"

extern s8 D_004960D9[];
extern u8 *g_mode_reset_word_0042855C;
extern void func_00310A70(f32 *, f32 *, s32, s32, s32);
void func_00310E40(void)
{
    f32 position[4];
    f32 color[4];
    u8 *scene = g_mode_reset_word_0042855C;

    position[0] = 320.0f;
    position[1] = 400.0f;
    position[2] = 0.0f;
    position[3] = 1.0f;
    color[0] = 1.0f;
    color[1] = 1.0f;
    color[2] = 1.0f;
    color[3] = 1.0f;
    if (1100.0f < *(f32 *)(scene + 8) && *(f32 *)(scene + 8) < 1300.0f)
        func_00310A70(position, color, *(s32 *)(scene + 0xF0), 0, 0x800000);
    else if (1400.0f <= *(f32 *)(scene + 8) && (*(f32 *)(scene + 8) < (*D_004960D9 == 0) ? 1600.0f : 1700.0f))
        func_00310A70(position, color, *(s32 *)(scene + 0xF0), 1, 0x800000);
}
