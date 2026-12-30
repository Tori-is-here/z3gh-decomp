#include "m2c_prelude.h"

M2C_UNK func_002BD700();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();
M2C_UNK set_record_word_0x38_to_minus_one();
extern u8 *g_mode_reset_word_004283C0;

void func_002891A0(void)
{
    u8 *temp_a0;
    s32 temp_a0_2;
    u8 *temp_a0_3;
    u8 *temp_a0_4;
    s32 var_s1;
    if (g_mode_reset_word_004283C0 == 0) {
        return;
    }
    func_002BD700();
    retire_tcb_record(*((s32 *)(g_mode_reset_word_004283C0 + 0x28)));
    temp_a0 = (u8 *)(*((s32 *)(g_mode_reset_word_004283C0 + 0x2C)));
    if (temp_a0 != 0) {
        retire_tcb_record(temp_a0);
        temp_a0_2 = *((s32 *)(g_mode_reset_word_004283C0 + 0x44));
        if (temp_a0_2 != 0) {
            set_record_word_0x38_to_minus_one(temp_a0_2);
        }
    }
    var_s1 = 0;
    temp_a0_2 = 0;
    do {
        temp_a0_3 = (u8 *)(*((s32 *)(g_mode_reset_word_004283C0 + temp_a0_2)));
        if (temp_a0_3 != 0) {
            release_file_request(temp_a0_3, 0);
        }
        temp_a0_4 = (u8 *)(*((s32 *)(g_mode_reset_word_004283C0 + temp_a0_2 + 0x14)));
        if (temp_a0_4 != 0) {
            release_file_work_reference(temp_a0_4);
        }
        var_s1 += 1;
        temp_a0_2 += 4;
    } while (var_s1 < 5);
    release_pool_block(g_mode_reset_word_004283C0);
    g_mode_reset_word_004283C0 = 0;
}
