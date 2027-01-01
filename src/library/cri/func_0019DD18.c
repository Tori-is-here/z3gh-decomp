#include "common.h"

typedef struct Timer {
    u8 pad_00[0x4];
    s32 unknown_04;
    u8 pad_08[0xD90];
    s32 unknown_D98;
    s32 unknown_D9C;
    s32 unknown_DA0;
    s32 unknown_DA4;
    u8 pad_DA8[0xC];
    s32 unknown_DB4;
    s32 unknown_DB8;
    s32 unknown_DBC;
    s32 unknown_DC0;
} Timer;

typedef struct Object {
    u8 pad_00[0x31E8];
    Timer *unknown_31E8;
} Object;

s32 func_00182BC8(s32, s32, s32);

void func_0019DD18(Object *arg0)
{
    Timer *timer = arg0->unknown_31E8;
    s32 time;
    s32 rate;
    s32 scale;
    s32 fixed;

    if (timer->unknown_DC0 > 0) {
        timer->unknown_D98 = timer->unknown_DC0;
        return;
    }
    time = timer->unknown_DB4;
    rate = timer->unknown_DB8;
    scale = timer->unknown_DBC;
    if (time <= 0 || rate <= 0) {
        fixed = timer->unknown_04;
        if (fixed > 0) {
            timer->unknown_D98 = fixed;
            return;
        }
        if (time <= 0)
            time = timer->unknown_D9C;
        if (rate <= 0) {
            rate = timer->unknown_DA0;
            scale = timer->unknown_DA4;
        }
        if (time <= 0 || rate <= 0) {
            timer->unknown_D98 = fixed;
            return;
        }
    }
    timer->unknown_D98 = func_00182BC8(time, scale, rate);
}
