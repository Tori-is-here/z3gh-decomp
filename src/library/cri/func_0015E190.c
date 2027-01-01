#include "common.h"

typedef struct Object {
    u8 pad_00[0x1];
    s8 unknown_01;
    s8 unknown_02;
    s8 unknown_03;
    u8 pad_04[0x10];
    s32 unknown_14;
    u8 pad_18[0xC];
    s32 unknown_24;
    s32 unknown_28;
    u8 pad_2C[0x8];
    s32 unknown_34;
    u8 pad_38[0xF];
    s8 unknown_47;
} Object;

void func_0015E190(Object *arg0)
{
    arg0->unknown_34 = 0;
    arg0->unknown_03 = 0;
    if (arg0->unknown_14 == 0)
        arg0->unknown_01 = 3;
    else
        arg0->unknown_01 = 2;
    arg0->unknown_02 = 0;
    arg0->unknown_24 = 0;
    arg0->unknown_28 = 0;
    arg0->unknown_47 = 1;
}
