#include "common.h"

typedef struct Object {
    s8 unknown_00;
    s8 unknown_01;
    u8 pad_02[0x2];
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
    s32 unknown_18;
    s32 unknown_1C;
    s32 unknown_20;
    s32 unknown_24;
    s8 unknown_28;
    u8 pad_29[0x3];
    s32 unknown_2C;
} Object;

void *memset(void *, s32, u32);

void func_00190488(Object *arg0)
{
    memset(arg0, 0, 0x40);
    arg0->unknown_00 = 0;
    arg0->unknown_01 = 0;
    arg0->unknown_04 = 0;
    arg0->unknown_08 = 0;
    arg0->unknown_0C = 0;
    arg0->unknown_10 = 0;
    arg0->unknown_14 = 0;
    arg0->unknown_18 = 0;
    arg0->unknown_1C = 0;
    arg0->unknown_20 = 0;
    arg0->unknown_24 = 0;
    arg0->unknown_28 = 0;
    arg0->unknown_2C = 0;
}
