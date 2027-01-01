#include "common.h"

typedef struct Inner {
    u8 pad_00[0xC];
    s32 unknown_0C;
    u8 pad_10[0x10];
    s32 unknown_20;
} Inner;

typedef struct Owner {
    u8 pad_00[0xFC8];
    Inner inner;
} Owner;

typedef struct Object {
    u8 pad_00[0x1C70];
    Owner *owner;
} Object;

s32 func_00199EC0(Object *);

s32 func_0019A9A8(Object *arg0)
{
    Inner *inner;

    if (func_00199EC0(arg0) == 0)
        return 1;
    inner = &arg0->owner->inner;
    if (inner->unknown_20 == 1)
        return 1;
    if (inner->unknown_0C >= 3)
        return 1;
    return 0;
}
