#include "m2c_prelude.h"
#include "vu_inline.h"

extern u8 *D_0042847C;

void func_002A6ED0(s32 arg0, s32 arg1, s32 arg2)
{
    vu_copy((void *)(M2C_FIELD(D_0042847C, s32 *, 0x5C) + arg1 * 0x30), (void *)arg2);
}
