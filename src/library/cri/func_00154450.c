#include "common.h"

u32 func_00154450(s32 arg0, u32 arg1, u32 arg2, u32 arg3)
{
    if (arg0 == 0)
        return (arg1 + (arg2 + arg3) + 0x21) / arg3 * arg3 - arg2;
    return (arg1 + (arg2 + arg3) + 0x39) / arg3 * arg3 - arg2;
}
