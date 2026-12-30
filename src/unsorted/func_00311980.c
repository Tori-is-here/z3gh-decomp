#include "m2c_prelude.h"

s32 func_00310990();
u8 * allocate_pool_block();
M2C_UNK memset_00125858();
M2C_UNK retire_tcb_record();
extern M2C_UNK D_004274C8[];
extern u8 *g_mode_reset_word_0042855C;
extern s8 D_004C6F10[];

void func_00311980(void)
{
    s32 temp_a0;
    u8 *temp_s0;
    g_mode_reset_word_0042855C = allocate_pool_block(0xf8, 0, D_004274C8, 0x392);
    memset_00125858(g_mode_reset_word_0042855C, 0, 0xf8);
    temp_s0 = g_mode_reset_word_0042855C;
    M2C_FIELD(temp_s0, s32 *, 8) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x14) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x18) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x1c) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x20) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x24) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x10) = func_00310990(*D_004C6F10);
    M2C_FIELD(temp_s0, s32 *, 0xD8) = 0;
    M2C_FIELD(temp_s0, s32 *, 0xDC) = 0;
    *((s32 *)(temp_s0 + 0xc)) = 0;
    temp_a0 = M2C_FIELD(temp_s0, s32 *, 0);
    if (temp_a0 == 0) {
        return;
    }
    retire_tcb_record(temp_a0);
    M2C_FIELD(temp_s0, s32 *, 0) = 0;
}
