#include "common.h"

s32 func_001A0878(s32 arg0, s32 arg1)
{
    u8 *value;
    value = (u8 *)(arg0 + (arg1 * 0x44));
    return *((s32 *)(value + 0x1BE4));
}
