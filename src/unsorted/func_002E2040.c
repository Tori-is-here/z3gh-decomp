#include "m2c_prelude.h"

void func_002E20C0(s32 arg0, f32 arg1);
extern M2C_UNK func_002E2020[];
extern s8 D_00428074;
extern u8 *g_mode_reset_word_00428500;

extern f32 D_0042803C;
void func_002E2040(void)
{
    f32 temp_f1;
    u8 *temp_s0;
    temp_s0 = g_mode_reset_word_00428500;
    func_002E20C0(0, *((f32 *)(temp_s0 + 0x3B8)) / 15.0f);
    temp_f1 = *((f32 *)(temp_s0 + 0x3B8));
    temp_f1 += D_0042803C;
    *((f32 *)(temp_s0 + 0x3B8)) = *((f32 *)(temp_s0 + 0x3B8)) + D_0042803C;
    if (!(temp_f1 < 15.0f)) {
        *((f32 *)(temp_s0 + 0x3B8)) = 0.0f;
        *((M2C_UNK **)(temp_s0 + 0x380)) = func_002E2020;
    }
}
