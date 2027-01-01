#include "common.h"

typedef struct Object {
    u8 pad_00[0x48];
    s32 unknown_48;
    u8 pad_4C[0x28A];
    s8 unknown_2D6;
    u8 pad_2D7[0x11];
    s16 unknown_2E8;
    s16 unknown_2EA;
    s16 unknown_2EC;
} Object;

void *memset(void *, s32, u32);

void func_0015D7F8(Object *arg0)
{
    if (arg0->unknown_2D6 == 1) {
        arg0->unknown_2D6 = 0;
        arg0->unknown_48 = (arg0->unknown_48 + 0x24);
    }
    arg0->unknown_2EA = -0x80;
    arg0->unknown_2E8 = 0;
    arg0->unknown_2EC = -0x80;
    memset((u8 *)arg0 + 0x2D7, 0, 0x10);
}
