#include "common.h"

typedef struct Object {
    u8 pad_00[0x1C70];
    s32 unknown_1C70;
} Object;

typedef struct Object2 {
    u8 pad_00[0xC];
    s32 unknown_0C;
} Object2;

void func_0019A990(Object *arg0)
{
    Object2 *temp_v1;

    temp_v1 = arg0->unknown_1C70 + 0xFC8;
    temp_v1->unknown_0C = (s32)(temp_v1->unknown_0C - 1);
}
