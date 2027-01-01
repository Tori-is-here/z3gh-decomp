#include "common.h"

typedef struct Inner {
    u8 pad_00[0x29C];
    s32 unknown_29C;
    s32 unknown_2A0;
    u8 pad_2A4[0x1C];
    s32 unknown_2C0;
} Inner;

typedef struct Object {
    u8 pad_00[0xCC0];
    volatile Inner inner;
} Object;

s32 func_0019E990(Object *);
s32 func_0019E9C8(Object *, volatile Inner *);

void func_0019E920(Object *arg0)
{
    volatile Inner *inner = &arg0->inner;

    if (func_0019E990(arg0) != 0)
        inner->unknown_29C += inner->unknown_2A0;
    if (func_0019E9C8(arg0, inner) != 0)
        inner->unknown_2C0 += inner->unknown_2A0;
}
