#include "m2c_prelude.h"

M2C_UNK func_002BD930();
M2C_UNK func_002FD100();
void * allocate_pool_block();
s32 queue_file_read_by_id();
extern u8 D_00426E30[];
extern void *D_00428528;

void func_002F08C0(void)
{
    void *temp_v0;
    temp_v0 = (D_00428528 = allocate_pool_block(0x18, 0, &D_00426E30, 0xF8));
    *((s32 *)(((s8 *)temp_v0) + 8)) = queue_file_read_by_id(0x30062, 0, 0);
    *((s32 *)temp_v0) = queue_file_read_by_id(0x107E5, 0, 0);
    *((s32 *)(((s8 *)temp_v0) + 4)) = queue_file_read_by_id(0x107E6, 0, 0);
    *((s32 *)(((s8 *)temp_v0) + 0xC)) = 0;
    *((s32 *)(((s8 *)temp_v0) + 0x10)) = 0;
    *((s32 *)(((s8 *)temp_v0) + 0x14)) = 0;
    func_002FD100();
    func_002BD930();
}
