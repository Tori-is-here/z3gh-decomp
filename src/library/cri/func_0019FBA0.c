#include "common.h"

typedef struct Inner {
    u8 pad_00[0x2A4];
    s32 unknown_2A4;
    s32 unknown_2A8;
    s32 unknown_2AC;
} Inner;

typedef struct Object {
    u8 pad_00[0x44];
    s32 unknown_44;
    u8 pad_48[0xC78];
    Inner inner;
} Object;

s32 func_00191F78(Object *);
s32 func_00191D58(Object *, s32);

s32 func_0019FBA0(Object *arg0, s32 arg1, s32 arg2)
{
    Inner *inner;

    if (func_00191F78(arg0) != 0)
        return func_00191D58(0, 0xFF000125);
    inner = &arg0->inner;
    inner->unknown_2A4++;
    inner->unknown_2A8 = arg1;
    inner->unknown_2AC = arg2;
    arg0->unknown_44 = 1;
    return 0;
}
