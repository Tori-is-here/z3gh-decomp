#include "m2c_prelude.h"

void * allocate_pool_block();
s32 queue_file_read_by_id();
extern u8 D_00422930[];
extern void *g_mode_reset_word_0042837C;

void func_00268140(void)
{
    void *temp_v0;
    g_mode_reset_word_0042837C = (temp_v0 = allocate_pool_block(0x10, 0, D_00422930, 0x72));
    *((s32 *)(((s8 *)temp_v0) + 0xC)) = 0;
    *((s32 *)(((s8 *)temp_v0) + 8)) = queue_file_read_by_id(0x30064, 0, 0);
    *((s32 *)temp_v0) = queue_file_read_by_id(0x107FC, 0, 0);
    *((s32 *)(((s8 *)temp_v0) + 4)) = queue_file_read_by_id(0x107FD, 0, 0);
}
