#include "common.h"

typedef struct Inner {
    u8 pad_00[0x1C];
    s32 unknown_1C;
} Inner;

typedef struct Object {
    u8 pad_00[0x48];
    s32 unknown_48;
    s32 pad_4C;
    s32 unknown_50;
    u8 pad_54[0x8F8];
    Inner inner;
} Object;

s32 func_0019ECE0(Object *, s32 *, s32 *);
s32 func_0019E0E8(Object *, s32);
s32 func_0019F218(s32, s32, s32, s32);

s32 func_0019BCF8(Object *arg0)
{
    s32 first;
    s32 second;
    Inner *inner = &arg0->inner;

    if (arg0->unknown_48 != 4 || arg0->unknown_50 == 1 || inner->unknown_1C == 1 ||
        func_0019ECE0(arg0, &first, &second) != 0)
        return 0;
    if (first < 0)
        return 0;
    return func_0019F218(func_0019E0E8(arg0, 54), 1000, first, second) != 0;
}
