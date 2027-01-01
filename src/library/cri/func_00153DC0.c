#include "common.h"

#define SWAP16(value) ((((value) >> 8) & 0xFF) | (((value) << 8) & 0xFF00))

s32 func_00153DC0(const u8 *arg0, s32 arg1, u8 *arg2, u8 *arg3)
{
    if (arg1 < 20)
        return -1;
    if ((u16)SWAP16(*(u16 *)&arg0[0]) != 0x8000)
        return -2;
    if ((s16)SWAP16(*(s16 *)&arg0[2]) < 16)
        return -1;
    *arg2 = arg0[18];
    *arg3 = arg0[19];
    return 0;
}
