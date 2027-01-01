/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libdma_00101CD8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sceDmaPause: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00397590.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

int disable_interrupts(void);
int enable_interrupts(void);
typedef struct {
    volatile unsigned int chcr;
} sceDmaChan;
unsigned int func_00102000(sceDmaChan *chan)
{
    int oldstat;
    unsigned int en;
    unsigned int chcr;

    oldstat = disable_interrupts();
    en = (*(volatile unsigned int *)0x1000F520);
    if (!(en & 0x10000)) {
        (*(volatile unsigned int *)0x1000F590) = en | 0x10000;
    }
    (*(volatile unsigned int *)0x1000E000);
    chcr = chan->chcr;
    chan->chcr = chcr & 0xFFFFFEFF;
    (*(volatile unsigned int *)0x1000F590) = en;
    if (oldstat) {
        enable_interrupts();
    }
    return chcr;
}
