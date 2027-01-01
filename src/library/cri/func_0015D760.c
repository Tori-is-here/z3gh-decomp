#include "common.h"

typedef struct Object {
    u8 pad_00[0x48];
    s32 unknown_48;
    u8 pad_4C[0x28A];
    s8 unknown_2D6;
} Object;

void func_0015D760(Object *arg0, s32 arg1, s32 arg2)
{
    if (arg0->unknown_2D6 != 1) {
        arg0->unknown_2D6 = 1;
        arg0->unknown_48 = (arg0->unknown_48 + 0x24);
    }
    (*(s16 *)((u8 *)((arg1 * 2) + (u8 *)arg0) + 0x2EA)) = arg2;
}
