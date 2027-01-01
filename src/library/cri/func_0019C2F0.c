#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    s32 unknown_04;
} Object;

s32 func_0019E0E8(s32, s32);

void func_0019C2F0(s32 arg0, s32 arg1, s32 arg2)
{
    s32 temp_v0;
    Object *temp_s0;

    temp_s0 = arg0 + 0x94C;
    temp_s0->unknown_04 = (s32)(temp_s0->unknown_04 + arg1);
    temp_v0 = func_0019E0E8(arg0, 0x25);
    if (temp_v0 != 0) {
        ((s32(*)(s32, s32, void *))temp_v0)(arg0, arg2, temp_s0);
    }
}
