/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg_001081F8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    char pad0[0xEC];
    unsigned int image_buff;
    int pad;
    int image_height;
    int image_size;
    char padFC[0x184 - 0xFC];
    int ps;
} Dec8248;
typedef struct {
    unsigned int base;
    int pad4, pad8;
    int mb_width, mb_height;
} Pic8248;
int disable_interrupts(void);
int enable_interrupts(void);
void func_00108248(Dec8248 *dec, Pic8248 *picture)
{
    int fields;
    unsigned int src = picture->base & 0x0FFFFFFF;
    unsigned int dst = dec->image_buff & 0x0FFFFFFF;
    unsigned int out;
    int srcstep, dststep, qwc;
    int f, i, intr;

    if (dec->ps == 3 || dec->image_height == 0) {
        srcstep = picture->mb_height * 384;
        qwc = srcstep >> 4;
        if (dec->image_height) {
            dststep = (dec->image_height >> 4) * 384;
        } else {
            dststep = srcstep;
        }
        fields = 1;
    } else {
        dststep = (dec->image_height >> 4) * 192;
        srcstep = (picture->mb_height >> 1) * 384;
        fields = 2;
        qwc = srcstep >> 4;
    }
    for (f = 0; f < fields; f++) {
        out = dst;
        for (i = 0; i < picture->mb_width; i++) {
            intr = disable_interrupts();
            *(volatile unsigned int *)0x1000D480 = 0;
            *(volatile unsigned int *)0x1000D410 = src;
            *(volatile unsigned int *)0x1000D420 = qwc;
            *(volatile unsigned int *)0x1000D400 = 0x101;
            if (intr) {
                enable_interrupts();
            }
            while (*(volatile unsigned int *)0x1000D400 & 0x100)
                ;
            intr = disable_interrupts();
            *(volatile unsigned int *)0x1000D080 = 0;
            *(volatile unsigned int *)0x1000D010 = out;
            *(volatile unsigned int *)0x1000D020 = qwc;
            *(volatile unsigned int *)0x1000D000 = 0x100;
            if (intr) {
                enable_interrupts();
            }
            while (*(volatile unsigned int *)0x1000D000 & 0x100)
                ;
            while (*(volatile unsigned int *)0x1000D020)
                ;
            out += dststep;
            src += srcstep;
        }
        dst += dec->image_size * 192;
    }
}
