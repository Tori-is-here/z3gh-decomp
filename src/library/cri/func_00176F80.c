#include "common.h"

typedef struct Object {
    u8 pad_00[0xD0];
    s32 unknown_D0;
    s32 unknown_D4;
} Object;

void func_00176C48(s32, s32);
s32 func_0017C8D0();

void func_00176F80(s32 arg0, s32 *arg1, s32 *arg2)
{
    Object *temp_s0;

    temp_s0 = arg0 + 0x158;
    if (func_0017C8D0() != 0) {
        func_00176C48(0, 0xFF03020E);
        return;
    }
    *arg1 = temp_s0->unknown_D0;
    *arg2 = temp_s0->unknown_D4;
}
