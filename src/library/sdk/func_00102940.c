/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    int base;
    int pad[3];
    int mb_height;
} Pic2940;
typedef struct {
    Pic2940 *ref, *prev, *decode, *image;
} Slot2940;
typedef struct {
    int dest;
    int pad;
    int intra, skipped, predicted;
    char pad14[0x140 - 0x14];
} Spr2940;
typedef struct {
    char pad0[0x12C];
    int error;
    char pad130[0x13C - 0x130];
    int mb_width;
    char pad140[0x184 - 0x140];
    int ps;
    char pad188[0x1C8 - 0x188];
    Slot2940 slots[3];
    char pad1F8[0x6C8 - 0x1F8];
    Spr2940 spr[1];
    char pad808[0x820 - 0x808];
    int mb_buffer;
} Dec2940;
extern char D_00414458[];
void func_00109790(Dec2940 *, char *, int);
void func_00102238(Dec2940 *, int, int, int, int, int *, int *, int *);
void func_00104BE8(Dec2940 *);
int func_00102940(Dec2940 *dec, int MBA, int MBAinc, int macroblock_type, int motion_type, int *PMV,
                  int *mv_field_sel, int *dmvector)
{
    int intra = macroblock_type & 1;
    int bx = MBA % dec->mb_width;
    int by = MBA / dec->mb_width;
    int x = bx * 16;
    int y = by * 16;
    Pic2940 *picture;

    if (intra) {
        while ((*(volatile unsigned int *)0x1000D400 >> 8) & 1)
            ;
        dec->spr[dec->mb_buffer].predicted = 0;
    } else {
        if ((unsigned int)(motion_type - 1) >= 3) {
            func_00109790(dec, D_00414458, motion_type);
            dec->error = 1;
            return 0;
        }
        func_00102238(dec, x, y, macroblock_type, motion_type, PMV, mv_field_sel, dmvector);
        while ((*(volatile unsigned int *)0x1000D400 >> 8) & 1)
            ;
        func_00104BE8(dec);
        dec->spr[dec->mb_buffer].predicted = 1;
    }
    if (MBAinc == 1 && (macroblock_type & 2)) {
        dec->spr[dec->mb_buffer].skipped = MBAinc;
    } else {
        dec->spr[dec->mb_buffer].skipped = 0;
    }
    dec->spr[dec->mb_buffer].intra = intra;
    if (dec->ps == 3) {
        dec->spr[dec->mb_buffer].dest =
            dec->slots[0].decode->base + (bx * dec->slots[0].decode->mb_height + by) * 384;
    } else {
        picture = dec->ps == 2 ? dec->slots[2].decode : dec->slots[1].decode;
        dec->spr[dec->mb_buffer].dest = picture->base + (bx * picture->mb_height + by) * 384;
    }
    return 1;
}
