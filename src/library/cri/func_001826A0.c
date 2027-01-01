#include "common.h"

typedef struct Object {
    u8 pad_00[0x18];
    s32 unknown_18;
    s32 unknown_1C;
} Object;

void func_001826A0(s32 arg0, s32 *arg1, s32 *arg2)
{
    Object *temp_a0;

    temp_a0 = arg0 + 0x78;
    *arg1 = temp_a0->unknown_18;
    *arg2 = temp_a0->unknown_1C;
}
