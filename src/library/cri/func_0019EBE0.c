#include "common.h"

typedef struct Timer {
    void *unknown_00;
    u8 pad_04[0x20];
    s32 time;
    s32 rate;
} Timer;

typedef struct Object {
    u8 pad_00[0xEC];
    Timer unknown_EC;
    Timer unknown_118;
} Object;

extern s32 D_003DEB30;
extern s32 D_003DEB34;

s32 func_00182BC8(s32, s32, s32);

s32 func_0019EBE0(Object *arg0, s32 arg1, s32 *arg2)
{
    Timer *first = &arg0->unknown_118;
    Timer *second = &arg0->unknown_EC;
    s32 time;
    s32 rate;
    s32 result;

    *arg2 = (s32)first->unknown_00;
    if (first->unknown_00 != 0) {
        time = first->time;
        rate = first->rate;
    } else if (second->time >= 0) {
        time = second->time;
        rate = second->rate;
    } else
        return -1;
    result = func_00182BC8(time, arg1, rate);
    D_003DEB30 = time;
    D_003DEB34 = result;
    return result;
}
