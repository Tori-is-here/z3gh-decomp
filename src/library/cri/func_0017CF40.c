#include "common.h"

typedef struct Info {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 pad_10[4];
} Info;

typedef struct Object {
    u8 pad_00[0x20];
    Info current;
    Info saved[3];
} Object;

s32 func_0017D060(Object *, u8 *, s32, s32 *, s32 *);

s32 func_0017CF40(Object *arg0, u8 *arg1, s32 arg2, u8 **arg3, s32 *arg4)
{
    s32 used;
    s32 flags;
    s32 result;

    do {
        if (arg2 < 4)
            break;
        result = func_0017D060(arg0, arg1, arg2, &used, &flags);
        arg1 += used;
        arg2 -= used;
        *arg4 |= flags;
        *arg3 += used;
    } while (result != 0);
    if (*arg4 & 0x20000) {
        Info *info = &arg0->current;
        s32 index;
        if (info->unknown_08 != 0)
            index = 0;
        else
            index = info->unknown_0C != 0 ? 1 : 2;
        arg0->saved[index] = *info;
    }
    return 0;
}
