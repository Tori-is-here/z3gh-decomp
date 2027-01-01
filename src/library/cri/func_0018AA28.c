#include "common.h"

typedef struct Object {
    u8 pad_00[0x4C];
    s32 unknown_4C;
} Object;

void func_0016B4A0(s32);

void func_0018AA28(Object *arg0)
{
    s32 temp_v0;

    temp_v0 = arg0->unknown_4C;
    if (temp_v0 != 0) {
        func_0016B4A0(temp_v0);
    }
}
