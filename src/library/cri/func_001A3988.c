#include "common.h"

typedef struct Object {
    s32 unknown_00;
    u8 pad_04[0x4];
    s32 unknown_08;
    s32 unknown_0C;
} Object;

void func_001A3988(Object *arg0)
{
    s32 temp_v0;

    temp_v0 = arg0->unknown_0C;
    arg0->unknown_0C = (s32)-temp_v0;
    arg0->unknown_00 = (s32)(arg0->unknown_00 + (temp_v0 * (arg0->unknown_08 - 1)));
}
