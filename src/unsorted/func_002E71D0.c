#include "m2c_prelude.h"

extern s8 D_00428074;
extern void *g_mode_reset_word_00428500;
extern void func_002E6D60();

extern f32 D_0042803C;
void func_002E71D0(void)
{
    f32 temp_f1;
    void *new_var;
    new_var = g_mode_reset_word_00428500;
    temp_f1 = *((f32 *)(((s8 *)new_var) + 0x3c8));
    temp_f1 += D_0042803C;
    *((f32 *)(((s8 *)new_var) + 0x3c8)) = *((f32 *)(((s8 *)new_var) + 0x3c8)) + D_0042803C;
    if (!(temp_f1 < 75.0f)) {
        *((s32 *)(((s8 *)new_var) + 0x3c8)) = 0;
        *((M2C_UNK **)(((s8 *)new_var) + 0x370)) = &func_002E6D60;
    }
}
