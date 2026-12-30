#include "m2c_prelude.h"

M2C_UNK func_002838E0();
void * allocate_pool_block();
s32 queue_file_read_by_id();
extern u8 D_00427570[];
extern void *D_00428568;

extern void func_00300520();
void func_00314360(void)
{
    void *temp_v0;
    temp_v0 = (D_00428568 = allocate_pool_block(0x14, 0, &D_00427570, 0x72));
    *((s32 *)(((s8 *)temp_v0) + 0xC)) = 0;
    *((s32 *)temp_v0) = queue_file_read_by_id(0x107E3, 0, 0);
    *((s32 *)(((s8 *)temp_v0) + 4)) = queue_file_read_by_id(0x107E4, 0, 0);
    func_002838E0();
    func_00300520();
}
