#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    s32 unknown_04;
    s32 unknown_08;
} Object;

typedef struct Object2 {
    u8 pad_00[0x4];
    s32 unknown_04;
    s32 unknown_08;
    u8 pad_0C[0x8];
    s8 unknown_14;
} Object2;

typedef struct Object3 {
    u8 pad_00[0x1];
    s8 unknown_01;
    s8 unknown_02;
} Object3;

void func_001A37F0(Object2 *arg0)
{
    Object *temp_v0;
    Object3 *temp_v1;

    temp_v1 = (u8 *)arg0 + 0x14;
    temp_v0 = (u8 *)arg0 + 8;
    temp_v0->unknown_04 = 0x1F;
    arg0->unknown_08 = 0;
    temp_v0->unknown_08 = 0x64;
    arg0->unknown_04 = 1;
    temp_v1->unknown_01 = 0x40;
    arg0->unknown_14 = 0;
    temp_v1->unknown_02 = -0x80;
}
