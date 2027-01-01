#include "common.h"

typedef struct Object {
    u8 pad_00[0x2F8];
    s32 unknown_2F8;
} Object;

s32 func_0017C8D0(s32 *);
s32 func_00176C48(s32, s32);

void func_00176E90(s32 *arg0, s32 *arg1)
{
    Object *var_s0;

    var_s0 = (u8 *)arg0 + 0x158;
    if (func_0017C8D0(arg0) != 0) {
        func_00176C48(0, -0xFCFDF3);
        return;
    }
    *arg1 = var_s0->unknown_2F8;
}
