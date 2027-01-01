#include "common.h"

s32 func_0019E0E8(void *, s32);
s32 func_001A0878(void *, s32);
s32 func_0018FE78(void *, s32);

s32 func_0019B920(void *arg0)
{
    u32 i;

    if (func_0019E0E8(arg0, 5) != 0 && func_001A0878(arg0, 6) != 0)
        return 1;
    if (func_0019E0E8(arg0, 6) != 0 && func_001A0878(arg0, 7) != 0)
        return 1;
    for (i = 0; i < 8; i++)
        if (func_0018FE78(arg0, i) != 0)
            return 1;
    return 0;
}
