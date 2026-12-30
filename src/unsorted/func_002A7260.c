#include "m2c_prelude.h"
#include "vu_inline.h"

extern u8 *D_0042847C;

void func_002A7260(s32 arg0, s32 arg1, s32 arg2, u8 *arg3)
{
    vu_copy((void *)(((u8 *)(*((s32 *)(*((s32 *)(0x48 + D_0042847C)) + arg0 * 4)) + 0xE0 * arg1)) +
                     0x50 * arg2 + 0x80),
            arg3);
}
