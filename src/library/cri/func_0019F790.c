#include "common.h"

typedef struct Time {
    u8 pad_00[8];
    s32 hours;
    s32 minutes;
    s32 seconds;
    s32 frames;
    s32 offset;
    s16 unknown_1C;
    s16 field;
} Time;

void func_0019F790(s32 arg0, Time *arg1, s32 *arg2, s32 *arg3)
{
    s32 hours = arg1->hours;
    s32 minutes = arg1->minutes;
    s32 seconds = arg1->seconds;
    s32 frames = arg1->frames + arg1->offset;
    s32 total;

    total = (seconds * 15 + minutes / 10) * 2;
    total += hours * 107892 + minutes * 1798;
    total += arg1->frames + arg1->offset;
    *arg2 = total * 1000 + arg1->field * 500;
    *arg3 = arg0;
}
