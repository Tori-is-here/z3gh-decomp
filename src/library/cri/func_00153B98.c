#include "common.h"

extern const char D_00417AD0[];

s32 memcmp(const void *, const void *, u32);

s32 func_00153B98(const u8 *arg0, s32 arg1, s16 *arg2)
{
    s32 offset;
    s32 start;
    s32 size;

    if (arg1 < 16)
        return 0;
    if ((arg0[1] | (arg0[0] << 8)) != 0x8000)
        return 0;
    offset = (arg0[2] << 8) | arg0[3];
    size = offset + 4;
    start = offset - 2;
    if (arg1 <= 0x7FFF)
        return 0;
    if (memcmp(arg0 + start, D_00417AD0, 6) != 0)
        return 0;
    if (arg2 != NULL)
        *arg2 = size;
    return 1;
}
