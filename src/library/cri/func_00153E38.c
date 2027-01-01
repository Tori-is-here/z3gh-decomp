#include "common.h"

#define SWAP16(value) ((((value) >> 8) & 0xFF) | (((value) << 8) & 0xFF00))

s32 func_00153DC0(const u8 *, s32, u8 *, u8 *);

s32 func_00153E38(const u8 *arg0, s32 arg1, s16 *arg2, s16 *arg3)
{
    u8 major;
    u8 minor;

    if (func_00153DC0(arg0, arg1, &major, &minor) != 0)
        return -1;
    if (major >= 4) {
        if (arg1 < 32)
            return -1;
        if ((u16)SWAP16(*(u16 *)&arg0[0]) != 0x8000)
            return -2;
        if ((s16)SWAP16(*(s16 *)&arg0[2]) < 28)
            return -1;
        arg2[0] = SWAP16(*(u16 *)&arg0[24]);
        arg3[0] = SWAP16(*(u16 *)&arg0[26]);
        arg2[1] = SWAP16(*(u16 *)&arg0[28]);
        arg3[1] = SWAP16(*(u16 *)&arg0[30]);
    } else {
        arg2[0] = arg3[0] = arg2[1] = arg3[1] = 0;
    }
    return 0;
}
