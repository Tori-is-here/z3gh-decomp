#include "m2c_prelude.h"
#include "vu_inline.h"

extern u8 *D_0042847C;

void func_002A72A0(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    vu_copy((void *)(0x70 + (((u8 *)(*((s32 *)(4 * arg0 + *((s32 *)(D_0042847C + 0x48)))) + 0xE0 * arg1)) +
                             0x50 * arg2)),
            (void *)arg3);
}
