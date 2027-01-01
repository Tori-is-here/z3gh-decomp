#include "common.h"

typedef struct Object {
    u8 pad_000[0x9DC];
    s32 mode;
} Object;

typedef struct Scale {
    s32 unknown_00;
    s32 unknown_04;
    s32 scale;
} Scale;

extern Scale D_003DEA90;

s32 func_0019EE20(Object *, s32 *, s32 *);
void func_0019FE40(Object *, s32, s32, s32 *);
void func_0019FEB8(Object *, s32 *, f32, f32);

void func_0019FCF0(Object *arg0, s32 arg1, s32 arg2, s32 *arg3, s32 arg4)
{
    s32 time;
    s32 rate;
    f32 wanted;
    f32 current;
    Scale *scale = &D_003DEA90;

    func_0019EE20(arg0, &time, &rate);
    if (rate == 1) {
        if (time == -2) {
            *arg3 = 1;
            return;
        }
        func_0019FE40(arg0, arg1, arg2, arg3);
        return;
    }
    time += rate * arg4 / scale->scale;
    wanted = (f32)arg1 * 10000.0f / (f32)arg2;
    current = (f32)time * 10000.0f / (f32)rate;
    if (arg0->mode != 1) {
        func_0019FEB8(arg0, arg3, wanted, current);
        return;
    }
    if (wanted <= current)
        *arg3 = arg0->mode;
    else
        *arg3 = 0;
}
