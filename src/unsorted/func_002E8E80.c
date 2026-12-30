#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of func_002E8E80 (.L002DFDE0). */

M2C_UNK flush_render_queue_records();
M2C_UNK set_render_runtime_word_00231E00();
extern s8 D_00428074;
extern u8 *g_mode_reset_word_00428500;
extern s16 D_004960B4[];
extern void func_002E3650();
extern void func_002E3910();
extern void func_002E3BA0();
extern void func_002E3ED0();

extern f32 D_0042803C;
void func_002E8E80(void)
{
    M2C_UNK (*temp_v0)();
    M2C_UNK (*temp_v0_10)();
    M2C_UNK (*temp_v0_11)();
    M2C_UNK (*temp_v0_2)();
    M2C_UNK (*temp_v0_3)();
    M2C_UNK (*temp_v0_4)();
    M2C_UNK (*temp_v0_5)();
    M2C_UNK (*temp_v0_6)();
    M2C_UNK (*temp_v0_7)();
    M2C_UNK (*temp_v0_8)();
    s8 *new_var;
    M2C_UNK (*temp_v0_9)();
    M2C_UNK (*temp_v1)();
    f32 temp_f0;
    f32 temp_f1;
    u8 *temp_s0;
    temp_s0 = g_mode_reset_word_00428500;
    set_render_runtime_word_00231E00(*D_004960B4);
    temp_v0 = *((M2C_UNK(**)())(temp_s0 + 0x370));
    new_var = temp_s0;
    if (temp_v0 != 0) {
        temp_v0();
    }
    temp_v1 = *((M2C_UNK(**)())(new_var + 0x370));
    if (temp_v1 == &func_002E3ED0 || temp_v1 == &func_002E3BA0 || temp_v1 == &func_002E3650 ||
        temp_v1 == &func_002E3910) {
        flush_render_queue_records();
        return;
    }
    temp_v0_2 = *((M2C_UNK(**)())(new_var + 0x374));
    if (temp_v0_2 != 0) {
        temp_v0_2();
    }
    temp_v0_3 = *((M2C_UNK(**)())(new_var + 0x378));
    if (temp_v0_3 != 0) {
        temp_v0_3();
    }
    temp_v0_4 = *((M2C_UNK(**)())(new_var + 0x37c));
    if (temp_v0_4 != 0) {
        temp_v0_4();
    }
    temp_v0_5 = *((M2C_UNK(**)())(new_var + 0x380));
    if (temp_v0_5 != 0) {
        temp_v0_5();
    }
    temp_v0_6 = *((M2C_UNK(**)())(new_var + 0x384));
    if (temp_v0_6 != 0) {
        temp_v0_6();
    }
    temp_v0_7 = *((M2C_UNK(**)())(new_var + 0x388));
    if (temp_v0_7 != 0) {
        temp_v0_7();
    }
    temp_f1 = (*((f32 *)(new_var + 0x3D0)) = *((f32 *)(new_var + 0x3D0)) + D_0042803C);
    if (!(temp_f1 <= 35.0f)) {
        *((f32 *)(new_var + 0x3fc)) = 1.0f;
        *((f32 *)(new_var + 0x3ec)) = 1.0f;
    } else {
        if (!(temp_f1 <= 25.0f)) {
            temp_f0 = (temp_f1 - 25.0f) / 10.0f;
            *((f32 *)(new_var + 0x3fc)) = temp_f0;
            *((f32 *)(new_var + 0x3ec)) = temp_f0;
        } else {
            *((f32 *)(new_var + 0x3fc)) = 0.0f;
            *((f32 *)(new_var + 0x3ec)) = 0.0f;
        }
    }
    temp_v0_8 = *((M2C_UNK(**)())(new_var + 0x38c));
    if (temp_v0_8 != 0) {
        temp_v0_8();
    }
    temp_v0_9 = *((M2C_UNK(**)())(new_var + 0x390));
    if (temp_v0_9 != 0) {
        temp_v0_9();
    }
    temp_v0_10 = *((M2C_UNK(**)())(new_var + 0x394));
    if (temp_v0_10 != 0) {
        temp_v0_10();
    }
    temp_v0_11 = *((M2C_UNK(**)())(new_var + 0x398));
    if (temp_v0_11 != 0) {
        temp_v0_11();
    }
    flush_render_queue_records();
}
