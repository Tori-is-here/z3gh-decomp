#include "common.h"

typedef struct Object {
    u8 pad_00[0x70];
    s32 unknown_70;
    s32 unknown_74;
    s32 unknown_78;
    s32 unknown_7C;
    u8 pad_80[0x50];
    s32 unknown_D0;
    s32 unknown_D4;
    u8 pad_D8[0x34C];
    s32 unknown_424;
    u8 pad_428[0xA0];
    s32 unknown_4C8;
    s32 unknown_4CC;
    s32 unknown_4D0;
    s32 unknown_4D4;
    s32 unknown_4D8;
    s32 unknown_4DC;
    u8 pad_4E0[0x4];
    s32 unknown_4E4;
    u8 pad_4E8[0x7C];
    s32 unknown_564;
} Object;

void *memset(void *, s32, u32);

void func_00177028(s32 arg0)
{
    Object *temp_s0;

    temp_s0 = arg0 + 0x158;
    memset(temp_s0, 0, 0x570);
    temp_s0->unknown_70 = 0;
    temp_s0->unknown_D4 = 1;
    temp_s0->unknown_564 = 0;
    temp_s0->unknown_74 = 0xFF;
    temp_s0->unknown_78 = 0xFF;
    temp_s0->unknown_4CC = temp_s0->unknown_4C8 = 0;
    temp_s0->unknown_4D0 = 0;
    temp_s0->unknown_4D4 = 0;
    temp_s0->unknown_4D8 = 0;
    temp_s0->unknown_4DC = 0;
    temp_s0->unknown_4E4 = 0;
    temp_s0->unknown_424 = 0;
    temp_s0->unknown_D0 = 0;
    temp_s0->unknown_7C = 0xFF;
}
