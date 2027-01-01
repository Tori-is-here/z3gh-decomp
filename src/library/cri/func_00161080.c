#include "common.h"

s32 func_00153C40(const u16 *, s32, s16 *, u8 *, u8 *, u8 *, u8 *, s32 *, s32 *, s32 *);

s32 func_00161080(const u16 *arg0, s32 arg1, s32 *arg2)
{
    s16 offset;
    u8 first;
    u8 second;
    u8 third;
    u8 fourth;
    s32 rate;
    s32 samples;
    s32 blocks;

    if (arg1 < 2)
        return 0;
    if ((u16)((*arg0 >> 8) | (*arg0 << 8)) != 0x8000)
        return 0;
    if (func_00153C40(arg0, arg1, &offset, &first, &second, &third, &fourth, &blocks, &rate, &samples) < 0)
        return 0;
    *arg2 = offset;
    return 1;
}
