#include "common.h"

typedef struct Object {
    u8 pad_00[0x50];
    s32 unknown_50;
    s32 unknown_54;
} Object;

void func_0015B1C8(Object *arg0, s32 arg1, s32 arg2)
{
    arg0->unknown_50 = arg1;
    arg0->unknown_54 = arg2;
}
