#include "common.h"

typedef struct Object {
    u8 pad_00[0x48];
    s32 unknown_48;
    s32 unknown_4C;
} Object;

void func_0015B1D8(Object *arg0, s32 arg1, s32 arg2)
{
    arg0->unknown_48 = arg1;
    arg0->unknown_4C = arg2;
}
