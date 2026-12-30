#include "m2c_prelude.h"

u8 * allocate_pool_block();
s32 queue_file_read_by_id();
extern M2C_UNK D_00426328[];
extern u8 *g_mode_reset_word_004284D4;

void func_002BD930(void)
{
    u8 *temp_v0;
    if (g_mode_reset_word_004284D4 != 0) {
        *((s32 *)(((s8 *)g_mode_reset_word_004284D4) + 8)) = *((s32 *)(((s8 *)g_mode_reset_word_004284D4) + 8)) + 1;
    } else {
        temp_v0 = (g_mode_reset_word_004284D4 = allocate_pool_block(0x68, 0, D_00426328, 0xA4));
        *((s32 *)temp_v0) = 0;
        *((s32 *)(temp_v0 + 4)) = 0;
        *((s32 *)(temp_v0 + 8)) = 0;
        *((s32 *)(temp_v0 + 0xC)) = queue_file_read_by_id(0x107F2, 0, 0);
        *((s32 *)(temp_v0 + 0x10)) = queue_file_read_by_id(0x107F3, 0, 0);
        *((s32 *)(temp_v0 + 0x14)) = 0;
        *((s32 *)(temp_v0 + 0x18)) = 0;
    }
}
