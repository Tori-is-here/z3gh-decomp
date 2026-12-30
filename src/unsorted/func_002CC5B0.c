#include "m2c_prelude.h"

M2C_UNK func_002BD930();
u8 * allocate_pool_block();
s32 queue_file_read_by_id();
extern M2C_UNK D_004266E8[];
extern u8 *g_mode_reset_word_004284E0;

void func_002CC5B0(void)
{
    u8 *temp_v0;
    g_mode_reset_word_004284E0 = (temp_v0 = allocate_pool_block(0x10, 0, D_004266E8, 0xC0));
    *((s32 *)(temp_v0 + 8)) = queue_file_read_by_id(0x30065, 0, 0);
    *((s32 *)temp_v0) = queue_file_read_by_id(0x10800, 0, 0);
    *((s32 *)(temp_v0 + 4)) = queue_file_read_by_id(0x10801, 0, 0);
    *((s32 *)(temp_v0 + 0xC)) = 0;
    func_002BD930();
}
