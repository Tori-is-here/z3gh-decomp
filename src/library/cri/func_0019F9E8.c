#include "common.h"

typedef struct Object {
    u8 pad_00[0x920];
    s32 unknown_920;
} Object;

extern s32 D_0041EE10[];

void func_0019F9E8(Object *arg0, s32 *arg1, s32 *arg2)
{
    s32 index = arg0->unknown_920;

    if (index == 0) {
        *arg1 = 0;
        *arg2 = 0x7512;
    } else {
        s32 rate = D_0041EE10[index];
        *arg1 = 1000;
        *arg2 = rate;
    }
}
