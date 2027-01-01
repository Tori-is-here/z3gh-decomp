#include "common.h"

typedef struct Object {
    u8 pad_00[0x2];
    s16 unknown_02;
    u8 pad_04[0x8];
    s8 unknown_0C;
    s8 unknown_0D;
    s8 unknown_0E;
    s8 unknown_0F;
    s32 unknown_10;
    s32 unknown_14;
    s32 unknown_18;
    s16 unknown_1C;
    u8 pad_1E[0x2];
    s32 unknown_20;
    s16 unknown_24;
    s16 unknown_26;
    s32 unknown_28;
    s32 unknown_2C;
    s32 unknown_30;
    s32 unknown_34;
    u8 pad_38[0x4];
    s32 unknown_3C;
    s32 unknown_40;
    s32 unknown_44;
    u8 pad_48[0x8];
    s32 unknown_50;
    s32 unknown_54;
    s32 unknown_58;
    void *unknown_5C;
    s32 unknown_60;
    s32 unknown_64;
    u8 pad_68[0x20];
    s32 unknown_88;
    volatile s32 unknown_8C;
    u8 pad_90[0x8];
    volatile s16 unknown_98;
    u8 pad_9A[0x2];
    void *unknown_9C;
} Object;

s32 func_001530D8(s32, s32, s16 *, s8 *, s8 *, s8 *, s8 *, s32 *, s32 *, s32 *, void *);

s32 func_00153308(Object *arg0, s32 arg1, s32 arg2)
{
    s16 size;

    arg0->unknown_02 = 1;
    if (func_001530D8(arg1, arg2, &size, &arg0->unknown_0C, &arg0->unknown_0D, &arg0->unknown_0F,
                      &arg0->unknown_0E, &arg0->unknown_14, &arg0->unknown_18, &arg0->unknown_10,
                      &arg0->unknown_9C) < 0)
        return 0;
    arg0->unknown_34 = 0;
    arg0->unknown_1C = 0;
    arg0->unknown_30 = 0;
    arg0->unknown_2C = 0;
    arg0->unknown_28 = 0;
    arg0->unknown_20 = 0;
    arg0->unknown_26 = 0;
    arg0->unknown_24 = 0;
    arg0->unknown_50 = arg0->unknown_0E;
    arg0->unknown_54 = arg0->unknown_0F;
    arg0->unknown_5C = arg0->unknown_3C;
    arg0->unknown_58 = arg0->unknown_10;
    arg0->unknown_88 = 0;
    arg0->unknown_60 = arg0->unknown_40;
    arg0->unknown_64 = arg0->unknown_44;
    arg0->unknown_98 = 1;
    arg0->unknown_8C = 0;
    return size;
}
