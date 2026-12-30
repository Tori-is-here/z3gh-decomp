#include "m2c_prelude.h"
#include "vu_inline.h"

extern u8 *D_0042847C;

void func_002A72E0(s32 arg0, s32 arg1, s32 arg2, u8 *arg3)
{
    vu_copy(
        0x60 + (arg2 * 0x50 + (((u8 *)(*((s32 *)(4 * arg0 + *((s32 *)(0x48 + D_0042847C)))))) + arg1 * 0xE0)),
        arg3);
}
