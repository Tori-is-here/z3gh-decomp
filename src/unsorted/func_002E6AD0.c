#include "m2c_prelude.h"

extern s8 D_00428074;
extern void *g_mode_reset_word_00428500;
void func_002E6640(void);

extern f32 D_0042803C;
void func_002E6AD0(void)
{
    void *menu = g_mode_reset_word_00428500;
    s8 *new_var;
    f32 value;
    value = (*((f32 *)(((u8 *)menu) + 0x3b4)) = *((f32 *)(((u8 *)menu) + 0x3b4)) + D_0042803C);
    if (!(value <= 35.0f)) {
        *((f32 *)((new_var = menu) + 0x3b4)) = 0.0f;
        func_002E6640();
    }
}
