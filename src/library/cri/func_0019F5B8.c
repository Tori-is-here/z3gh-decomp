#include "common.h"

typedef struct Object {
    u8 pad_00[8];
    s32 hours;
    s32 minutes;
    s32 seconds;
    s32 unknown_14;
    s32 unknown_18;
    u8 pad_1C[2];
    s16 unknown_1E;
} Object;

void func_0019F5B8(s32 arg0, Object *arg1, s32 *arg2, s32 *arg3)
{
    s32 rest;
    s32 time;

    rest = arg1->seconds * arg0 + arg1->unknown_1E * 500;
    time =
        arg1->hours * arg0 * 3600 + arg1->minutes * arg0 * 60 + (arg1->unknown_14 + arg1->unknown_18) * 1000;
    *arg2 = rest + time;
    *arg3 = arg0;
}
