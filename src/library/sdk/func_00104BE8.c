/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg_00104BE8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    unsigned int src;
    int pad;
    void *block[4];
    void *block_right[4];
    char pad28[0x12C - 0x28];
    int pred_count;
    char pad130[0x10];
} Spr_X;
typedef struct {
    char pad0[0x5A0];
    Spr_X spr[2];
    char pad820[0x820 - 0x5A0 - 0x280];
    int mb_buffer;
    char pad824[0x87C - 0x824];
    int f87C;
} Dec_X;
extern unsigned long long D_004286C0[64];
int disable_interrupts(void);
int enable_interrupts(void);
void func_00104BE8(Dec_X *dec)
{
    unsigned long long *tag;
    int count;
    int intr;
    int i;

    if (dec->f87C == 0) {
        tag = (unsigned long long *)(((unsigned int)D_004286C0 & 0x0FFFFFFF) | 0x20000000);
        count = dec->spr[dec->mb_buffer].pred_count;
        for (i = 0; i < count; i++) {
            unsigned long long a0, a1;
            unsigned long long ref = 3;
            unsigned long long id;

            a0 = (unsigned int)dec->spr[dec->mb_buffer].block[i] & 0x0FFFFFFF;
            a1 = (unsigned int)dec->spr[dec->mb_buffer].block_right[i] & 0x0FFFFFFF;
            id = i == count - 1 ? 0 : 3;
            tag[0] = (a0 << 32) | (ref << 28) | 48;
            tag[2] = (a1 << 32) | (id << 28) | 48;
            tag += 4;
        }
        intr = disable_interrupts();
        __asm__("sync");
        *(volatile unsigned int *)0x1000D480 = dec->spr[dec->mb_buffer].src;
        *(volatile unsigned int *)0x1000D430 = (unsigned int)D_004286C0;
        *(volatile unsigned int *)0x1000D420 = 0;
        *(volatile unsigned int *)0x1000D400 = 0x105;
        if (intr) {
            enable_interrupts();
        }
    }
}
