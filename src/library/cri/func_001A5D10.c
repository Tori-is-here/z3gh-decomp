#include "common.h"

s32 func_001A5BE8(const char *, s32);
s32 strncmp_001287D8(const char *, const char *, u32);

extern const char D_0041F720[];
extern const char D_0041F728[];

s32 func_001A5D10(const char *arg0, s32 arg1)
{
    s32 result;

    if (arg0 == NULL || arg1 < 0)
        return 0;
    if ((u32)func_001A5BE8(arg0, arg1) < 2)
        return 0;
    arg0 += 0x15;
    if (strncmp_001287D8(arg0, D_0041F720, 1) == 0)
        result = 1;
    else if (strncmp_001287D8(arg0, D_0041F728, 1) == 0)
        result = 2;
    else
        result = 0;
    return result;
}
