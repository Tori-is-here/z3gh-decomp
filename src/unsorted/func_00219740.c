#include "m2c_prelude.h"

M2C_UNK func_0020FA70();
extern void (*const D_004212F4[])();
extern void (*const D_004212F8[])();

void func_00219740(void *arg0)
{
    s8 *p = arg0;
    s32 buf[4];
    func_0020FA70(buf);
    *((s16 *)(p + 0x20)) = 0x15;
    *((s16 *)(p + 0x22)) = 0;
    *((s16 *)(p + 0x24)) = 0;
    D_004212F4[0](p);
    *((s16 *)(p + 0x20)) = 5;
    *((s32 *)(p + 0x28)) = 0x3F800000;
    D_004212F8[0](p);
    *((s32 **)(p + 4)) = buf;
    *((s16 *)(p + 0x20)) = 0x16;
    D_004212F4[0](p);
}
