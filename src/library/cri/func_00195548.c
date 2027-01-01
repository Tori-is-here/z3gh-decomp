#include "common.h"

typedef struct State {
    s32 words[9];
    s32 unknown_24;
    s32 pad_28;
} State;

typedef struct Inner {
    u8 pad_00[0x10];
    s32 unknown_10;
    u8 pad_14[0xC];
    s32 unknown_20;
} Inner;

typedef struct Object {
    u8 pad_00[0xD28];
    State source;
    State target;
    u8 pad_D80[0xEE8];
    Inner inner;
} Object;

s32 func_0018F6A0(Object *, s32);

void func_00195548(Object *arg0)
{
    State *target = &arg0->target;
    Inner *inner = &arg0->inner;
    s32 index = inner->unknown_10;

    if (inner->unknown_20 < 0)
        inner->unknown_20 = func_0018F6A0(arg0, index) + 4;
    if (target->unknown_24 < 0)
        *target = arg0->source;
}
