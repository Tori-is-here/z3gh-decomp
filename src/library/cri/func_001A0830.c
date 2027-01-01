#include "common.h"

void func_001A0830(s32 arg0, u32 arg1, s32 arg2)
{
    s32 value;
    value = arg0 + (arg1 * 0x44);
    *((s32 *)((value) + 0x1BE0)) = arg2;
}
