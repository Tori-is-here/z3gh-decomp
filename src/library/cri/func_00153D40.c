#include "common.h"

#define SWAP16(value) ((((value) >> 8) & 0xFF) | (((value) << 8) & 0xFF00))

s32 func_00153D40(const u8 *arg0, s32 arg1, s16 *arg2)
{
    if (arg1 < 18)
        return -1;
    if ((u16)SWAP16(*(u16 *)&arg0[0]) != 0x8000)
        return -2;
    if ((s16)SWAP16(*(s16 *)&arg0[2]) < 14)
        return -1;
    *arg2 = SWAP16(*(u16 *)&arg0[16]);
    return 0;
}
