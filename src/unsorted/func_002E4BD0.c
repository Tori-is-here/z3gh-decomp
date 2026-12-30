#include "m2c_prelude.h"

M2C_UNK func_00320990();
M2C_UNK func_00320A60();
M2C_UNK retire_tcb_record();
extern s8 D_00428074;
extern u8 *g_mode_reset_word_00428500;

extern f32 D_0042803C;
void func_002E4BD0(s32 arg0)
{
    f32 temp_f1;
    s32 temp_s1;
    u8 *temp_s0;
    temp_s0 = g_mode_reset_word_00428500;
    temp_s1 = *((s32 *)(temp_s0 + 0x35c));
    if (((s32 *)(temp_s0 + 0x360))[temp_s1] == -1) {
        return;
    }
    func_00320A60(temp_s1, 0x80);
    temp_f1 = (*((f32 *)(temp_s0 + 0x358)) = *((f32 *)(temp_s0 + 0x358)) + D_0042803C);
    if (!(temp_f1 <= 60.0f)) {
        func_00320990(temp_s1);
        retire_tcb_record(arg0);
        *((s32 *)(temp_s0 + 0x354)) = 0;
    }
}
