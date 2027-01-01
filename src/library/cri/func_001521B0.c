#include "common.h"

typedef struct Object {
    u8 pad_00[0x78];
    s32 unknown_78;
    s32 unknown_7C;
} Object;

void func_001521B0(Object *arg0, s32 arg1, s32 arg2)
{
    arg0->unknown_78 = arg1;
    arg0->unknown_7C = arg2;
}
