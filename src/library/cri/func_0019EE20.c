#include "common.h"

typedef struct Object {
    u8 pad_00[0x280];
    s32 unknown_280;
    s32 unknown_284;
} Object;

s32 func_0019EE20(s32 arg0, s32 *arg1, s32 *arg2)
{
    Object *temp_a0;

    temp_a0 = arg0 + 0xCC0;
    *arg1 = temp_a0->unknown_280;
    *arg2 = temp_a0->unknown_284;
    return 0;
}
