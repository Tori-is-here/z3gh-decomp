#include "common.h"

typedef struct Object {
    u8 pad_000[0x134];
    s32 unknown_134;
    s32 unknown_138;
    u8 pad_13C[8];
    s32 unknown_144;
    s32 unknown_148;
    s32 unknown_14C;
    s32 unknown_150;
    u8 pad_154[0x704];
    s32 unknown_858;
} Object;

extern const char D_004145C8[];
extern const char D_004145F0[];

u32 func_00104728(Object *, s32);
void func_00109738(Object *, const char *);

void func_00106448(Object *arg0)
{
    u32 bits;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    u32 level;

    arg0->unknown_858 = 1;
    *(u32 *)0x10002010 = *(volatile u32 *)0x10002010 & 0xFF7FFFFF;
    bits = func_00104728(arg0, 28);
    a = (bits >> 1) & 0xFFF;
    arg0->unknown_150 = (bits >> 17) & 3;
    b = (bits >> 13) & 3;
    c = (bits >> 15) & 3;
    if (arg0->unknown_150 != 1)
        func_00109738(arg0, D_004145C8);
    arg0->unknown_14C = (bits >> 19) & 1;
    level = bits >> 20;
    bits = func_00104728(arg0, 16);
    d = bits >> 8;
    if (level != 0x48 && level != 0x58 && level != 0x44)
        func_00109738(arg0, D_004145F0);
    arg0->unknown_134 = (c << 12) | (arg0->unknown_134 & 0xFFF);
    arg0->unknown_138 = (b << 12) | (arg0->unknown_138 & 0xFFF);
    arg0->unknown_144 += a << 18;
    arg0->unknown_148 += d << 10;
}
