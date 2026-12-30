#include "m2c_prelude.h"

M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();
extern u8 *g_mode_reset_word_004283C4;
extern s32 g_mode_reset_word_004283C8;

void func_00289E40(void)
{
    u8 *temp_a0;
    u8 *temp_a0_2;
    s32 var_s1;
    s32 var_s0;
    if ((g_mode_reset_word_004283C8 = g_mode_reset_word_004283C8 - 1) > 0) {
        return;
    }
    if (g_mode_reset_word_004283C8 < 0) {
        g_mode_reset_word_004283C8 = 0;
        return;
    }
    retire_tcb_record(*((s32 *)(g_mode_reset_word_004283C4 + 0x38)));
    var_s1 = 0;
    var_s0 = 0;
    do {
        temp_a0 = (u8 *)(*((s32 *)(g_mode_reset_word_004283C4 + var_s0 + 0x20)));
        if (temp_a0 != 0) {
            release_file_request(temp_a0, 0);
        }
        temp_a0_2 = (u8 *)(*((s32 *)(g_mode_reset_word_004283C4 + var_s0 + 0x28)));
        if (temp_a0_2 != 0) {
            release_file_work_reference(temp_a0_2);
        }
        var_s1 += 1;
        var_s0 += 4;
    } while (var_s1 < 2);
    release_pool_block(g_mode_reset_word_004283C4);
    g_mode_reset_word_004283C4 = 0;
}
