#include "common.h"

typedef struct Inner {
    u8 pad_00[0x24];
    s32 unknown_24;
} Inner;

typedef struct Info {
    s32 words[158];
    s32 position;
    s32 scale;
} Info;

typedef struct Object {
    u8 pad_000[0x48];
    s32 unknown_48;
    s32 unknown_4C;
    s32 unknown_50;
    u8 pad_054[0x8F8];
    Inner inner;
    u8 pad_974[0x34C];
    Info info;
} Object;

s32 func_0019E0E8(Object *, s32);
s32 func_0019B920(Object *);
s32 func_0018FE98(Object *, s32);
s32 func_001A0890(Object *, s32);
s32 func_0019B9C0(Object *);
s32 func_0019EE20(Object *, s32 *, s32 *);
s32 func_00182BC8(s32, s32, s32);
s32 func_0019F218(s32, s32, s32, s32);

s32 func_0019B6C0(Object *arg0)
{
    Inner *inner = &arg0->inner;
    Info *info;
    s32 a;
    s32 b;
    s32 scale;
    s32 position;

    if (func_0019E0E8(arg0, 67) == 0)
        return 0;
    if (func_0019E0E8(arg0, 15) == 0)
        return 0;
    if (arg0->unknown_50 != 0)
        return 0;
    if (arg0->unknown_48 != 4)
        return 0;
    if (func_0019B920(arg0) != 0)
        return 0;
    if (func_0019E0E8(arg0, 5) == 1 && inner->unknown_24 == 0)
        return 0;
    if (func_0019E0E8(arg0, 6) == 1 && func_0018FE98(arg0, 2) > 0)
        return 0;
    if (func_001A0890(arg0, 1) != 0 && func_0018FE98(arg0, 0) > 0)
        return 0;
    if (func_0019E0E8(arg0, 5) == 1 && func_0019B9C0(arg0) != 0)
        return 0;
    func_0019EE20(arg0, &a, &b);
    info = &arg0->info;
    scale = info->scale;
    position = info->position;
    position -= func_00182BC8(func_0019E0E8(arg0, 68), scale, 1000000);
    if (a <= 0 || position <= 0)
        return 0;
    return func_0019F218(a, b, position, scale) == 0;
}
