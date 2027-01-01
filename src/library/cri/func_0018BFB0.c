#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
    s32 unknown_44;
    s32 unknown_48;
    s32 unknown_4C;
} Object;

s32 *func_00185CF8();

void func_0018BFB0(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Object *temp_v0;

    temp_v0 = func_00185CF8(arg0);
    temp_v0->unknown_40 = arg0;
    temp_v0->unknown_44 = arg1;
    temp_v0->unknown_48 = arg2;
    temp_v0->unknown_4C = arg3;
}
