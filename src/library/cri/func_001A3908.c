#include "common.h"

typedef struct Object {
    u8 pad_00[0x14];
    s8 unknown_14;
} Object;

typedef struct Object2 {
    u8 pad_00[0x1];
    s8 unknown_01;
    s8 unknown_02;
} Object2;

void func_001A3908(Object *arg0, s8 arg1, s8 arg2, s8 arg3)
{
    Object2 *temp_a0;

    temp_a0 = (u8 *)arg0 + 0x14;
    arg0->unknown_14 = arg1;
    temp_a0->unknown_01 = arg2;
    temp_a0->unknown_02 = arg3;
}
