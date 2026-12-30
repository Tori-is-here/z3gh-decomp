#include "m2c_prelude.h"
#include "vu_inline.h"

extern u8 *D_0042847C;

void func_002A7320(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    vu_copy(((u8 *)(*((s32 *)(*((s32 *)(D_0042847C + 0x48)) + arg0 * 4)) + arg1 * 0xE0)) +
                ((u32)(arg2 * 0x50)) + 0x50,
            (void *)arg3);
}
