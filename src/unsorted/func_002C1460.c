#include "m2c_prelude.h"

M2C_UNK func_002BD930();
void * allocate_pool_block();
s32 queue_file_read_by_id();
extern M2C_UNK D_004264E0[];
extern void *g_mode_reset_word_004284D8;

void func_002C1460(void)
{
    void *temp_v0;
    g_mode_reset_word_004284D8 = (temp_v0 = allocate_pool_block(0x1C, 0, D_004264E0, 0xD0));
    *((s32 *)(((s8 *)temp_v0) + 8)) = queue_file_read_by_id(0x30063, 0, 0);
    *((s32 *)(((s8 *)temp_v0) + 0x14)) = 0;
    *((s32 *)temp_v0) = queue_file_read_by_id(0x107F6, 0, 0);
    *((s32 *)(((s8 *)temp_v0) + 4)) = queue_file_read_by_id(0x107F7, 0, 0);
    *((s32 *)(((s8 *)temp_v0) + 0xC)) = 0;
    *((s32 *)(((s8 *)temp_v0) + 0x10)) = 0;
    *((s32 *)(((s8 *)temp_v0) + 0x18)) = 0;
    func_002BD930();
}
