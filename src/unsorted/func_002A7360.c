#include "m2c_prelude.h"
#include "vu_inline.h"

extern u8 *D_0042847C;

void func_002A7360(s32 arg0, s32 arg1, s32 arg2, u8 *arg3)
{
    vu_copy((void *)(((u8 *)(*((s32 *)(*((s32 *)(D_0042847C + 0x48)) + arg0 * 4)) + arg1 * 0xE0)) +
                     arg2 * 0x50 + 0x40),
            arg3);
}
