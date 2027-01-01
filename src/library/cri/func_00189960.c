#include "common.h"

typedef struct Object {
    u8 pad_00[0x1A4];
    s32 unknown_1A4;
    s32 unknown_1A8;
} Object;

typedef struct Object2 {
    u8 pad_00[0x4];
    s32 unknown_04;
    s32 unknown_08;
} Object2;

void func_00189960(Object *arg0)
{
    Object2 *temp_v0;

    temp_v0 = (u8 *)arg0 + 0x1A8;
    arg0->unknown_1A8 = 0;
    temp_v0->unknown_04 = 0;
    temp_v0->unknown_08 = 0;
    arg0->unknown_1A4 = -1;
}
