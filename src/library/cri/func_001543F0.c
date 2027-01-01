#include "common.h"

#define SWAP16(value) ((((value) >> 8) & 0xFF) | (((value) << 8) & 0xFF00))

s32 func_001543F0(const u8 *arg0, s32 arg1, s16 *arg2)
{
    if (arg1 < 16)
        return -1;
    if ((u16)SWAP16(*(u16 *)&arg0[0]) != 0x8001)
        return -2;
    *arg2 = SWAP16(*(s16 *)&arg0[2]) + 4;
    return 0;
}
