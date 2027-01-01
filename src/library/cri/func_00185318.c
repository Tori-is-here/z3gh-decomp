#include "common.h"

typedef struct Object {
    u8 pad_00[0x188];
    s32 unknown_188;
    s32 unknown_18C;
} Object;

void func_00185318(Object *arg0, s32 *arg1, s32 *arg2)
{
    s32 first = arg0->unknown_188;

    *arg2 = arg0->unknown_18C;
    *arg1 = first;
}
