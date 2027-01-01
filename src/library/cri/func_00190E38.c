#include "common.h"

typedef struct Object {
    u8 pad_00[0x1];
    u8 unknown_01;
    u8 unknown_02;
    u8 unknown_03;
} Object;

typedef struct Object2 {
    s8 unknown_00;
    s8 unknown_01;
    s8 unknown_02;
    s8 unknown_03;
    s8 unknown_04;
    s8 unknown_05;
    s8 unknown_06;
    s8 unknown_07;
    s8 unknown_08;
    s8 unknown_09;
    s8 unknown_0A;
} Object2;

void func_00190E38(Object2 *arg0, Object *arg1)
{
    u8 temp_a2;
    u8 temp_a3;
    u8 temp_v0;

    temp_a2 = arg1->unknown_02;
    temp_a3 = arg1->unknown_01;
    temp_v0 = arg1->unknown_03;
    arg0->unknown_00 = ((temp_a3 >> 1) & 3);
    arg0->unknown_01 = (temp_a3 & 1);
    arg0->unknown_02 = (temp_a2 >> 4);
    arg0->unknown_03 = ((temp_a2 >> 2) & 3);
    arg0->unknown_04 = ((temp_a2 >> 1) & 1);
    arg0->unknown_05 = (temp_a2 & 1);
    arg0->unknown_06 = (temp_v0 >> 6);
    arg0->unknown_07 = ((temp_v0 >> 4) & 3);
    arg0->unknown_08 = ((temp_v0 >> 3) & 1);
    arg0->unknown_09 = ((temp_v0 >> 2) & 1);
    arg0->unknown_0A = (temp_v0 & 3);
}
