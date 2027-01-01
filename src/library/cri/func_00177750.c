#include "common.h"

typedef struct Object {
    u8 pad_00[0x114];
    s32 unknown_114;
    s32 unknown_118;
    u8 pad_11C[0x250];
    s32 unknown_36C;
    u8 pad_370[0xC];
    s32 unknown_37C;
    u8 pad_380[0xA0];
    s32 unknown_420;
    u32 unknown_424;
} Object;

extern s32 D_0041C840;
extern s32 D_0041C850;

void func_00177750(Object *arg0)
{
    s32 temp_v0_2;
    u32 temp_v0;

    if (arg0->unknown_118 == 3) {
        arg0->unknown_424 = 0;
        arg0->unknown_420 = 0;
        goto block_5;
    } else {
        temp_v0 = arg0->unknown_424;
    }
    arg0->unknown_424 = (temp_v0 + 1);
    arg0->unknown_420 = (temp_v0 - (((s32)(temp_v0 + (temp_v0 >> 0x1F)) >> 1) * 2));
block_5:
    temp_v0_2 = arg0->unknown_114 * 4;
    arg0->unknown_36C = (s32) * (s32 *)((u8 *)&D_0041C840 + temp_v0_2);
    arg0->unknown_37C = (s32) * (s32 *)((u8 *)&D_0041C850 + temp_v0_2);
}
