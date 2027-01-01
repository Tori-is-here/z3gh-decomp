#include "common.h"

extern const char D_0041E918[];

s32 strncmp_001287D8(const u8 *, const char *, u32);

s32 func_0018C8B0(const u8 *arg0, s32 arg1, s32 *arg2)
{
    *arg2 = (s32)0x120;
    if (arg1 < 0x120)
        return 0;
    if (arg0[0] != 0x80)
        return 0;
    if (arg0[1] != 0)
        return 0;
    return strncmp_001287D8(arg0 + 0x11A, D_0041E918, 6) == 0;
}
