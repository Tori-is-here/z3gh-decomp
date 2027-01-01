#include "common.h"

typedef struct Inner {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
} Inner;

typedef struct Object {
    s32 unknown_00;
    Inner inner;
} Object;

void func_0019CFD8(Object *arg0)
{
    s32 value = 3;
    u32 state = -value;
    Inner *inner = &arg0->inner;

    inner->unknown_08 = 1;
    inner->unknown_04 = state;
    value = 0;
    arg0->unknown_00 = value;
    inner->unknown_00 = value;
}
