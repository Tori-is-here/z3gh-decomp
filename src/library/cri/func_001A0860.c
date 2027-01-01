#include "common.h"

void func_001A0860(s32 arg0, s32 arg1, s32 arg2)
{
    u8 *value;
    value = ((u8 *)(arg0 + (arg1 * 0x44))) + 0x1BE4;
    *((s32 *)value) = arg2;
}
