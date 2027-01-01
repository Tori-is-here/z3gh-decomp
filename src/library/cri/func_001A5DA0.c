#include "common.h"

u32 func_001A5BE8(void *, s32);
s32 strncmp_001287D8(const char *, const char *, u32);

extern s8 D_0041F6F0;

s32 func_001A5DA0(void *arg0, s32 arg1)
{
    if ((arg0 == 0) || (arg1 < 0)) {
        return 0;
    }
    if (!(func_001A5BE8(arg0, arg1) >= 2)) {
        return 0;
    }
    return strncmp_001287D8(arg0 + 0x16, &D_0041F6F0, 1) != 0;
}
