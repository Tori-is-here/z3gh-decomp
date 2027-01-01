#include "common.h"

typedef struct Object {
    u8 pad_00[0x29C];
    volatile s32 unknown_29C;
    u8 pad_2A0[0x24];
    s32 unknown_2C4;
    u8 pad_2C8[0x8];
    volatile s32 unknown_2D0;
} Object;

s32 func_0019E0E8(void *, s32);

void func_0019E9F0(void *arg0, Object *arg1)
{
    if (func_0019E0E8(arg0, 71) == 1) {
        arg1->unknown_2C4 = arg1->unknown_29C;
    } else {
        arg1->unknown_2C4 = arg1->unknown_2D0;
    }
}
