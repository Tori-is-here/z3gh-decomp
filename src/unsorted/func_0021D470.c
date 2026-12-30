#include "m2c_prelude.h"

extern u8 *D_00427A04;
extern f32 D_00428304;

void func_0021D470(void)
{
    u8 *p;
    f32 time;
    f32 start;
    f32 elapsed;
    f32 duration;
    f32 ramp;
    f32 value;
    s32 state;
    s32 mode;
    p = D_00427A04;
    time = *((f32 *)(p + 0x1080)) + D_00428304;
    *((f32 *)(p + 0x1080)) = time;
    if (!(time <= *((f32 *)(p + 0x1088)))) {
        *((s32 *)(p + 0x1078)) = 0;
        return;
    }
    start = *((f32 *)(p + 0x1084));
    if (time < start) {
        return;
    }
    elapsed = time - start;
    duration = *((f32 *)(p + 0x108C));
    ramp = *((f32 *)(p + 0x1090));
    mode = *((s32 *)(p + 0x107C));
    switch (mode) {
    case 0:
        if (!(elapsed < ramp)) {
            elapsed -= ramp;
            *((s32 *)(p + 0x1078)) = 1;
            duration -= ramp;
        }
        break;

    case 1:
        duration -= ramp;
        if (!(elapsed < duration)) {
            *((s32 *)(p + 0x1078)) = 3;
        }
        break;

    case 2:
        duration /= 2.0f;
        ramp /= 2.0f;
        if (!(elapsed < duration)) {
            elapsed -= duration;
            if (!(elapsed < ramp)) {
                elapsed -= ramp;
                *((s32 *)(p + 0x1078)) = 1;
                duration -= ramp;
            }
        } else {
            duration -= ramp;
            if (!(elapsed < duration)) {
                *((s32 *)(p + 0x1078)) = 3;
            }
        }
        break;

    case 3:
        duration /= 2.0f;
        ramp /= 2.0f;
        if (!(elapsed < duration)) {
            elapsed -= duration;
            if (!(elapsed < duration)) {
                *((s32 *)(p + 0x1078)) = 3;
            }
        } else {
            duration -= ramp;
            if (!(elapsed < ramp)) {
                elapsed -= ramp;
                *((s32 *)(p + 0x1078)) = 1;
                duration -= ramp;
            }
        }
        break;
    }

    state = *((s32 *)(p + 0x1078));
    switch (state) {
    case 1:
        value = 1.0f - elapsed / duration;
        break;

    case 2:
        value = elapsed / duration;
        break;

    case 3:
        value = 1.0f;
        break;

    default:
        value = 0.0f;
        break;
    }

    if (value < 0.0f) {
        value = 0.0f;
    }
    if (!(value <= 1.0f)) {
        value = 1.0f;
    }
    *((f32 *)(p + 0x10AC)) = value;
}
