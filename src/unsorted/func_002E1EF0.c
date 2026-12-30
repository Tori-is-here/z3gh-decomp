#include "m2c_prelude.h"

extern s8 D_00428074;
extern void *g_mode_reset_word_00428500;
extern void func_002E1D90();

extern f32 D_0042803C;
void func_002E1EF0(void)
{
    f32 temp_f1;
    s8 *a;
    a = g_mode_reset_word_00428500;
    temp_f1 = (*((f32 *)(a + 0x3c0)) = *((f32 *)(a + 0x3c0)) + D_0042803C);
    if (!(temp_f1 <= 60.0f)) {
        *((s32 *)(a + 0x3c0)) = 0;
        *((void **)(a + 0x388)) = &func_002E1D90;
    }
}
