#include "common.h"

void memcpy(s32, s32, s32);

s32 func_001870B8(s32 arg0, s32 arg1, s32 arg2)
{
    memcpy(arg2, arg0 + 0x70000000, arg1);
    return 0;
}
