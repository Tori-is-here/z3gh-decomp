#include "m2c_prelude.h"

s32 func_00145040(s32, s32, s32, s32 *);
s32 func_00145200(s32, s32, f32);
extern f32 D_004960D0[];

void func_002DBE60(s32 buttons, s32 *selection, s32 count, s32 policy)
{
    s32 upper[2] = {0, count - 1u};
    s32 lower[2] = {count - 1, 0};
    s32 old;
    old = *selection;
    if (buttons & 0x80) {
        *selection = old - 1u;
        if (*selection < 0) {
            *selection = upper[policy];
        }
    } else if (buttons & 0x20) {
        *selection += 1u;
        if (*selection >= count) {
            *selection = lower[policy];
        }
    }
    if (old != *selection) {
        func_00145200(0, 0, *D_004960D0);
        if (!(*D_004960D0 <= 0.0f)) {
            func_00145040(0, 0, 2, 0);
        }
    }
}
