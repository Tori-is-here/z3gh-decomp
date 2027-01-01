#include "common.h"

typedef struct Inner {
    u8 pad_00[0x1C];
    s32 unknown_1C;
} Inner;

typedef struct Object {
    u8 pad_00[0x48];
    s32 unknown_48;
    u8 pad_4C[0x4];
    s32 unknown_50;
    u8 pad_54[0x8F8];
    Inner unknown_94C;
} Object;

s32 func_0019E990(Object *arg0)
{
    Inner *inner = &arg0->unknown_94C;

    if (arg0->unknown_48 != 4)
        return 0;
    if (arg0->unknown_50 != 0)
        return 0;
    return inner->unknown_1C == 0;
}
