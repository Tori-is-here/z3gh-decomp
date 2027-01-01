/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    int a0;
    int z4;
    int z8;
    int zC;
    unsigned char p10[0x28 - 0x10];
    int a28;
    int z2C;
    unsigned char p30[0x38 - 0x30];
    int z38;
    int tbl0;
    int tbl1;
    int tbl2;
    int tbl3;
    unsigned char p4C[0x54 - 0x4C];
    int work;
    int wksize;
    unsigned char p5C[0x64 - 0x5C];
    int splitField;
    unsigned char p68[0x70 - 0x68];
    int z70;
    unsigned char p74[0x90 - 0x74];
} SfxHn_F5D0;
void *memset(void *s, int c, unsigned int n);
void func_001A4290(SfxHn_F5D0 *hn, int work, int wksize)
{
    int base;
    memset(hn, 0, 0x90);
    base = (work + 31) & ~31;
    hn->z8 = 0;
    hn->zC = 0;
    hn->a28 = 1;
    hn->a0 = 1;
    hn->z2C = 0;
    hn->z38 = 0;
    hn->tbl0 = base;
    hn->tbl1 = base + 0x400;
    hn->tbl2 = base + 0x800;
    hn->tbl3 = base + 0xC00;
    hn->work = work;
    hn->wksize = wksize;
    hn->splitField = -1;
    hn->z70 = 0;
    hn->z4 = 0;
}
