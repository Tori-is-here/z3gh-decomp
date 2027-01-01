#include "common.h"

typedef struct Object {
    u8 pad_00[0x3];
    s8 unknown_03;
    u8 pad_04[0x28];
    s32 unknown_2C;
    s32 unknown_30;
    s32 unknown_34;
    s32 unknown_38;
    s32 unknown_3C;
    s32 unknown_40;
    s32 unknown_44;
    u8 pad_48[0x50];
    s32 unknown_98;
    u8 pad_9C[0x4];
    s32 unknown_A0;
    s32 unknown_A4;
} Object;

void func_00159FF8(Object *arg0)
{
    arg0->unknown_38 = 0x7FFFFFFF;
    arg0->unknown_A4 = 0;
    arg0->unknown_98 = 0;
    arg0->unknown_2C = 0;
    arg0->unknown_30 = 0;
    arg0->unknown_34 = 0;
    arg0->unknown_40 = 0;
    arg0->unknown_44 = 0;
    arg0->unknown_03 = 0;
    arg0->unknown_A0 = 0;
    arg0->unknown_3C = -1;
}
