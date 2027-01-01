#include "common.h"

typedef struct Info {
    s32 words[4];
    s32 unknown_10;
    s32 unknown_14[3];
    s32 unknown_20;
} Info;

extern Info D_0044A988;
extern u8 D_0044A9B0[];
extern u8 D_0044A9B8[];

void *memset(void *, s32, u32);

void func_00193DD8(Info *arg0)
{
    D_0044A988 = *arg0;
    D_0044A988.unknown_10 = (D_0044A988.unknown_10 + 63) & ~63;
    D_0044A988.unknown_20 = (D_0044A988.unknown_20 + 63) & ~63;

    memset(D_0044A9B0, 0, 8);
    memset(D_0044A9B8, 0, 64);
}
