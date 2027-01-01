#include "common.h"

typedef struct Object {
    u8 pad_00[0xE4];
    s32 unknown_E4;
    u8 pad_E8[0x214];
    s32 unknown_2FC;
} Object;

void func_00176C48(s32, s32);
s32 func_0017C8D0();

void func_00176EF0(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3)
{
    Object *temp_s0;

    temp_s0 = arg0 + 0x158;
    if (func_0017C8D0() != 0) {
        func_00176C48(0, 0xFF03020F);
        return;
    }
    *arg1 = temp_s0->unknown_2FC << 0xB;
    *arg2 = temp_s0->unknown_E4;
    *arg3 = -1;
}
