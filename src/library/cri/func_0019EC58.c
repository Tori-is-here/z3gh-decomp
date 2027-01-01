#include "common.h"

typedef struct Object {
    u8 pad_00[0x144];
    s32 unknown_144;
    s32 unknown_148;
} Object;

void func_0019EC58(Object *arg0, s32 arg1, s32 arg2)
{
    arg0->unknown_144 = arg1;
    arg0->unknown_148 = arg2;
}
