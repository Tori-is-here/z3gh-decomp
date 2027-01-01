#include "common.h"

typedef struct Object {
    u8 pad_00[0xD];
    s8 unknown_0D;
    s8 unknown_0E;
    s8 unknown_0F;
    u8 pad_10[0x38];
    s32 unknown_48;
    s32 unknown_4C;
    u8 pad_50[0x24];
    s32 unknown_74;
    u8 pad_78[0x18];
    s32 unknown_90;
    s32 unknown_94;
    s16 unknown_98;
} Object;

void func_00152540(Object *arg0, s32 arg1, s32 arg2)
{
    if (arg0->unknown_98 == 0) {
        arg0->unknown_48 = arg1;
        arg0->unknown_4C = arg2 / arg0->unknown_0F;
        arg0->unknown_74 = 0;
        arg0->unknown_90 = 0;
        arg0->unknown_94 = 0;
    } else {
        arg0->unknown_48 = arg1;
        arg0->unknown_4C = arg2 / (arg0->unknown_0D / 8 * arg0->unknown_0E);
        arg0->unknown_74 = 0;
        arg0->unknown_90 = 0;
        arg0->unknown_94 = 0;
    }
}
