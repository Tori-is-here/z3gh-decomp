#include "m2c_prelude.h"

extern s8 D_00428074;
extern void *g_mode_reset_word_00428500;
extern void func_002E2040();

extern f32 D_0042803C;
void func_002E2270(void)
{
    f32 temp_f1;
    void *new_var;
    new_var = g_mode_reset_word_00428500;
    temp_f1 = *((f32 *)(((s8 *)new_var) + 0x3b8));
    temp_f1 += D_0042803C;
    *((f32 *)(((s8 *)new_var) + 0x3b8)) = *((f32 *)(((s8 *)new_var) + 0x3b8)) + D_0042803C;
    if (!(temp_f1 < 60.0f)) {
        *((s32 *)(((s8 *)new_var) + 0x3b8)) = 0;
        *((M2C_UNK **)(((s8 *)new_var) + 0x380)) = &func_002E2040;
    }
}
