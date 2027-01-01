#include "common.h"

typedef struct Object {
    u8 pad_00[0x48];
    s32 unknown_48;
    u8 pad_4C[0x2A2];
    s8 unknown_2EE;
    u8 pad_2EF[0x1];
    s32 unknown_2F0;
    s32 unknown_2F4;
} Object;

void func_0015D848(Object *arg0, s32 arg1, s32 arg2)
{
    if (arg0->unknown_2EE != 1) {
        arg0->unknown_2EE = 1;
        arg0->unknown_2F0 = arg1;
        arg0->unknown_2F4 = arg2;
        arg0->unknown_48 += (arg2 + 0x7FF) / 0x800 * 0x800 + 4;
    }
}
