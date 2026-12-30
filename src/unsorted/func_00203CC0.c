#include "m2c_prelude.h"
#include "vu_inline.h"

void func_00203CC0(u8 *arg0)
{
    u8 *temp_a3;
    u8 *temp_a2;
    temp_a3 = *((u8 **)(arg0 + 8));
    temp_a2 = *((u8 **)(arg0 + 0xC));
    vu_copy((void *)(temp_a2 + 0x10), (u8 *)(*((s32 *)(arg0 + 0x10))));
    vu_copy(temp_a2 + 0x20, (u8 *)(*((s32 *)(arg0 + 0x14))));
    *((f32 *)(temp_a2 + 0x50)) = *((f32 *)(temp_a3 + 0x44));
    *((f32 *)(temp_a2 + 0x54)) = *((f32 *)(temp_a3 + 0x48));
}
