#include "common.h"

typedef struct Object {
    u8 pad_00[0x80];
    s32 unknown_80;
    s32 unknown_84;
} Object;

void func_001521C0(Object *arg0, s32 arg1, s32 arg2)
{
    arg0->unknown_80 = arg1;
    arg0->unknown_84 = arg2;
}
