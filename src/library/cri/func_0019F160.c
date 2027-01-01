#include "common.h"

typedef struct Inner {
    u8 pad_00[0x298];
    s32 unknown_298;
} Inner;

typedef struct Object {
    u8 pad_00[0x44];
    s32 unknown_44;
    u8 pad_48[0xC78];
    Inner inner;
} Object;

s32 func_00191F78(Object *);
s32 func_00191D58(Object *, s32);

s32 func_0019F160(Object *arg0)
{
    Inner *inner;

    if (func_00191F78(arg0) != 0)
        return func_00191D58(0, 0xFF000122);
    inner = &arg0->inner;
    inner->unknown_298++;
    arg0->unknown_44 = 1;
    return 0;
}
