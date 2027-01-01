#include "common.h"

typedef struct Inner {
    u8 pad_000[0x2C8];
    s32 (*unknown_2C8)(s32, s32 *, s32 *);
    volatile s32 unknown_2CC;
    volatile s32 unknown_2D0;
    volatile s32 unknown_2D4;
    s32 unknown_2D8;
    s32 unknown_2DC;
} Inner;

typedef struct Object {
    u8 pad_000[0xCC0];
    Inner inner;
} Object;

s32 func_0019F110(Object *, s32 *, s32 *);
s32 func_0019E990(Object *);

s32 func_0019F018(Object *arg0, s32 *arg1, s32 *arg2)
{
    Inner *inner;
    s32 time;
    s32 rate;
    s32 result;

    if (func_0019F110(arg0, arg1, arg2) == 0)
        return 0;
    inner = &arg0->inner;
    if (inner->unknown_2C8 == NULL) {
        *arg1 = -2;
        *arg2 = 1;
        return 0;
    }
    result = inner->unknown_2C8(inner->unknown_2DC, &time, &rate);
    if (func_0019E990(arg0) != 0 && inner->unknown_2CC != -5) {
        s32 step = time - inner->unknown_2CC;
        if (step < 0)
            step = step + inner->unknown_2D8 + 1;
        inner->unknown_2D0 += step;
    }
    inner->unknown_2CC = time;
    inner->unknown_2D4 = rate;
    *arg1 = inner->unknown_2D0;
    *arg2 = inner->unknown_2D4;
    return result;
}
