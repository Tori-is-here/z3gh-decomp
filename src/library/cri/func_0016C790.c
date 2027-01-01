#include "common.h"

typedef struct Object {
    u8 pad_00[0x8];
    s32 *unknown_08;
    s32 *unknown_0C;
    u8 pad_10[0x4];
    s32 unknown_14;
    s32 unknown_18;
} Object;

void func_0016C790(Object *arg0)
{
    s32 i;

    for (i = 0; i < 0x60; i++) {
        arg0->unknown_08[i] = 0;
        arg0->unknown_0C[i] = 0;
    }
    arg0->unknown_14 = 0;
    arg0->unknown_18 = 0x40;
}
