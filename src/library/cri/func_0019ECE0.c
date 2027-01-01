#include "common.h"

typedef struct Clock {
    s32 unknown_00;
    u8 pad_04[0x20];
    s32 unknown_24;
    s32 unknown_28;
} Clock;

typedef struct Inner {
    u8 pad_00[0x144];
    s32 unknown_144;
    s32 unknown_148;
} Inner;

typedef struct Object {
    u8 pad_00[0xCC0];
    union {
        Inner inner;
        struct {
            u8 pad_00[0x118];
            Clock clock;
        } part;
    } data;
} Object;

s32 func_0019EE08(Object *, s32 *, s32 *);
s32 func_00182BC8(s32, s32, s32);

s32 func_0019ECE0(Object *arg0, s32 *arg1, s32 *arg2)
{
    Clock *clock = &arg0->data.part.clock;
    Inner *inner = &arg0->data.inner;
    s32 result = func_0019EE08(arg0, arg1, arg2);

    if (*arg2 == 1)
        return result;
    if (*arg2 == inner->unknown_148)
        *arg1 += inner->unknown_144;
    else if (clock->unknown_00 != 0)
        *arg1 += func_00182BC8(clock->unknown_24, *arg2, clock->unknown_28);
    return result;
}
