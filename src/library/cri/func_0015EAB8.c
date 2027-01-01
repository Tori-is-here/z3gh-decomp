#include "common.h"

typedef struct Object {
    u8 pad_00[0x10];
    s32 unknown_10;
    s32 unknown_14;
} Object;

void func_0015EAB8(Object *arg0, s32 arg1)
{
    arg0->unknown_14 = arg1;
    arg0->unknown_10 = (s32)(arg1 << 0xB);
}
