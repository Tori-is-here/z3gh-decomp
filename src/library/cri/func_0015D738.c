#include "common.h"

typedef struct Object {
    u8 pad_00[0x48];
    s32 unknown_48;
    u8 pad_4C[0x28A];
    s8 unknown_2D6;
    u8 pad_2D7[0x11];
    s16 unknown_2E8;
} Object;
void func_0015D738(Object *arg0, s32 arg1)
{
    if (arg0->unknown_2D6 != 1) {
        arg0->unknown_2D6 = 1;
        arg0->unknown_48 += 0x24;
    }
    arg0->unknown_2E8 = arg1;
}
