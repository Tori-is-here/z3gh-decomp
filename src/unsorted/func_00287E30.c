#include "m2c_prelude.h"

M2C_UNK func_002BD700();
M2C_UNK release_file_request();
M2C_UNK release_pool_block();
extern u8 *g_mode_reset_word_004283BC;

void func_00287E30(void)
{
    u8 *temp_a0;
    u8 *temp_a0_2;
    u8 *temp_a0_3;
    u8 *temp_a0_4;
    u8 *temp_s0;
    temp_s0 = g_mode_reset_word_004283BC;
    M2C_FIELD(temp_s0, s32 *, 0x10) = M2C_FIELD(temp_s0, s32 *, 0x10) - 1;
    if (M2C_FIELD(temp_s0, s32 *, 0x10) == 0) {
        temp_a0 = (u8 *)M2C_FIELD(temp_s0, s32 *, 0);
        if (temp_a0 != 0) {
            release_file_request(temp_a0, 0);
        }
        temp_a0_2 = (u8 *)M2C_FIELD(temp_s0, s32 *, 4);
        if (temp_a0_2 != 0) {
            release_file_request(temp_a0_2, 0);
        }
        temp_a0_3 = M2C_FIELD(temp_s0, u8 **, 0xC);
        if (temp_a0_3 != NULL) {
            release_pool_block(temp_a0_3);
        }
        temp_a0_4 = M2C_FIELD(temp_s0, u8 **, 8);
        if (temp_a0_4 != NULL) {
            release_pool_block(temp_a0_4);
        }
        release_pool_block(temp_s0);
        g_mode_reset_word_004283BC = NULL;
        func_002BD700();
    }
}
