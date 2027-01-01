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
} Object2;

void func_001A38C8(Object *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Object2 *temp_v0;

    temp_v0 = (u8 *)arg0 + 8;
    arg0->unknown_08 = arg3;
    temp_v0->unknown_04 = arg1;
    temp_v0->unknown_08 = arg2;
    arg0->unknown_04 = 1;
}
