/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg_00104BE8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void FlushCache_0010A4E0(int);
int disable_interrupts(void);
int enable_interrupts(void);
void func_00107180(unsigned char *dec, unsigned char *data, int size)
{
    unsigned long long *tag = (unsigned long long *)(((unsigned int)(dec + 0x1180) + 15) >> 4 << 4);
    unsigned long long *first = tag;
    int intr;

    while (size > 0) {
        int chunk = size < 0xFFF40 ? size : 0xFFF40;
        unsigned long long addr = (unsigned int)data & 0x0FFFFFFF;
        unsigned long long ref = 3;
        int qwc = (chunk + 15) / 16;
        unsigned long long id;

        size -= chunk;
        id = size ? ref : 0;
        *tag = (addr << 32) | (id << 28) | (unsigned int)qwc;
        __asm__("sync");
        data += chunk;
        tag += 2;
    }
    FlushCache_0010A4E0(0);
    intr = disable_interrupts();
    *(volatile unsigned int *)0x1000B430 = (unsigned int)first & 0x0FFFFFFF;
    *(volatile unsigned int *)0x1000B420 = 0;
    *(volatile unsigned int *)0x1000B400 = 0x105;
    if (intr) {
        enable_interrupts();
    }
}
