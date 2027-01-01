#include "common.h"

typedef struct Inner {
    u8 pad_00[0x2A0];
    s32 unknown_2A0;
} Inner;

typedef struct Object {
    u8 pad_00[0x920];
    s32 unknown_920;
    u8 pad_924[0x39C];
    Inner inner;
} Object;

extern s32 D_0041EE10[];

s32 func_00191F78(Object *);
s32 func_00191D58(void *, u32);
s32 func_00182BC8(s32, s32, s32);

s32 func_0019FAA0(Object *arg0, s32 *arg1)
{
    Inner *inner;

    *arg1 = -1;
    if (func_00191F78(arg0) != 0)
        return func_00191D58(NULL, 0xFF000118);
    inner = &arg0->inner;
    if (arg0->unknown_920 == 0)
        return 0;
    *arg1 = func_00182BC8(D_0041EE10[arg0->unknown_920], inner->unknown_2A0, 1000);
    return 0;
}
