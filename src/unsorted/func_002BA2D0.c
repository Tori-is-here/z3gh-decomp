#include "m2c_prelude.h"

s32 func_00289170();
M2C_UNK func_002891A0();

void func_002BA2D0(u8 *arg0)
{
    s32 *p;
    if (func_00289170() == 8) {
        p = (s32 *)(arg0 + 0x30);
        *((s32 *)(arg0 + 0x1C)) = (*((s32 *)(arg0 + 0x34)) == 0) ? (0) : (*((s32 *)(arg0 + 0x34)));
        p[1] = 0;
        func_002891A0();
    }
}
