#include "m2c_prelude.h"

void func_002E20C0(s32 arg0, f32 arg1);
extern s8 D_00428074;
extern u8 *g_mode_reset_word_00428500;

extern f32 D_0042803C;
void func_002E1F90(void)
{
    f32 temp_f1;
    f32 temp_f1_2;
    f32 var_f12;
    u8 *temp_s0;
    temp_s0 = g_mode_reset_word_00428500;
    temp_f1 = *((f32 *)(temp_s0 + 0x3B8));
    if (temp_f1 < 20.0f) {
        var_f12 = 1.0f - temp_f1 / 20.0f;
    } else {
        var_f12 = 0.0f;
    }
    func_002E20C0(0, var_f12);
    temp_f1_2 = (*((f32 *)(temp_s0 + 0x3B8)) = *((f32 *)(temp_s0 + 0x3B8)) + D_0042803C);
    if (!(temp_f1_2 < 30.0f)) {
        *((s32 *)(temp_s0 + 0x380)) = 0;
    }
}
