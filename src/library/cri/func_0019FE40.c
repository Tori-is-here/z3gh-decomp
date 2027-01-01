#include "common.h"

typedef struct Inner {
    u8 pad_00[0x2C0];
    volatile s32 unknown_2C0;
} Inner;

typedef struct Object {
    u8 pad_00[0xCC0];
    Inner inner;
} Object;

extern s32 D_003DEA90[];

s32 func_00176790(s32, s32, s32, s32);

void func_0019FE40(Object *arg0, s32 arg1, s32 arg2, s32 *arg3)
{
    Inner *inner = &arg0->inner;
    s32 *rate = D_003DEA90;

    if (inner->unknown_2C0 < 0) {
        inner->unknown_2C0 = 0;
        *arg3 = 1;
    } else if (func_00176790(arg1, arg2, inner->unknown_2C0, rate[2]) != 0)
        *arg3 = 1;
    else
        *arg3 = 0;
}
