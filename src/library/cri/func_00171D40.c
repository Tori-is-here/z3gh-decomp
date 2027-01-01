#include "common.h"

extern s32 D_003D9B00;

s32 func_00171D40(u32 arg0)
{
    if (arg0 >= 7) {
        return 0;
    }
    return *(volatile s32 *)((u8 *)&D_003D9B00 + (arg0 * 4));
}
