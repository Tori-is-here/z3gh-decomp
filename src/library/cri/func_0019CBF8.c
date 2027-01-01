#include "common.h"

typedef struct Object {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
} Object;

void *memset(void *, s32, u32);

void func_0019CBF8(Object *arg0, s32 arg1, s32 arg2)
{
    s32 temp_s0;
    u32 temp_s2;

    temp_s0 = ((u32)(arg1 + 3) >> 2) * 4;
    temp_s2 = arg2 - 4;
    memset(temp_s0, 0, temp_s2);
    arg0->unknown_00 = temp_s0;
    arg0->unknown_04 = ((s32)temp_s2 / 12);
    arg0->unknown_08 = 0;
    arg0->unknown_0C = 0;
    arg0->unknown_10 = 0;
}
