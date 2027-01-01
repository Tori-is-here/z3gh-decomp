#include "common.h"

typedef struct Object {
    u8 pad_00[0x3C];
    s32 unknown_3C;
    u8 pad_40[0x20];
    s32 unknown_60;
} Object;

void func_0015D6F0(Object *arg0, s32 arg1)
{
    arg0->unknown_3C = arg1;
    arg0->unknown_60 = arg1;
}
