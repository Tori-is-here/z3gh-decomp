#include "common.h"

typedef struct Object {
    u8 pad_00[0xC];
    s32 unknown_0C;
    u8 pad_10[0x118];
    s64 unknown_128;
    s64 unknown_130;
} Object;

void func_001A0A58(Object *arg0, s64 *arg1)
{
    if (arg0->unknown_0C == 0)
        arg0->unknown_128 += arg0->unknown_130 * arg1[0] / arg1[1];
}
