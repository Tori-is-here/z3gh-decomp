#include "common.h"

typedef struct Object {
    u8 pad_00[0x29C];
    volatile s32 unknown_29C;
    u8 pad_2A0[0x24];
    volatile s32 unknown_2C4;
    u8 pad_2C8[0x8];
    volatile s32 unknown_2D0;
    volatile s32 unknown_2D4;
} Object;

s32 func_0019E0E8(void *, s32);

extern s32 D_003DEA90[];

void func_0019EA38(void *arg0, Object *arg1, s32 *arg2, s32 *arg3)
{
    s32 *settings = D_003DEA90;
    s32 start;

    if (func_0019E0E8(arg0, 0x47) == 1) {
        start = arg1->unknown_2C4;
        *arg2 = arg1->unknown_29C - start;
        *arg3 = settings[2];
    } else {
        *arg2 = arg1->unknown_2D0 - arg1->unknown_2C4;
        *arg3 = arg1->unknown_2D4;
    }
}
