#include "m2c_prelude.h"

void * allocate_pool_block();
s32 queue_file_read_by_id();
extern u8 D_004229F8[];
extern void *g_mode_reset_word_00428388;

void func_0026D1F0(void)
{
    void *temp_v0;
    temp_v0 = (g_mode_reset_word_00428388 = allocate_pool_block(0x1C, 0, &D_004229F8, 0x90));
    *((s32 *)(((s8 *)temp_v0) + 0x18)) = 0;
    *((s32 *)(((s8 *)temp_v0) + 8)) = queue_file_read_by_id(0x30066, 0, 0);
    *((s32 *)(((s8 *)temp_v0) + 0x14)) = 0;
    *((s32 *)temp_v0) = queue_file_read_by_id(0x10806, 0, 0);
    *((s32 *)(((s8 *)temp_v0) + 4)) = queue_file_read_by_id(0x10807, 0, 0);
    *((s32 *)(((s8 *)temp_v0) + 0xC)) = 0;
    *((s32 *)(((s8 *)temp_v0) + 0x10)) = 0;
}
