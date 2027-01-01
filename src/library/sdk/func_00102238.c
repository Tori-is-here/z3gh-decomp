/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    int base;
} Pic2238;
typedef struct {
    Pic2238 *ref_image, *prev_image, *decode, *image;
} Slot2238;
typedef struct {
    int dest;
    int pred_count;
    char pad8[0x140 - 8];
} Spr2238;
typedef struct {
    char pad0[0x130];
    int second_field;
    char pad134[0x160 - 0x134];
    int picture_coding_type;
    char pad164[0x184 - 0x164];
    int picture_structure;
    char pad188[0x1C8 - 0x188];
    Slot2238 slots[3];
    char pad1F8[0x6C8 - 0x1F8];
    Spr2238 spr[1];
    char pad808[0x820 - 0x808];
    int mb_buffer;
} Dec2238;
extern char D_004143F8[];
extern char D_00414418[];
extern char D_00414438[];
void func_00109790(Dec2238 *, char *, int);
void func_001020B0(Dec2238 *, int DMV[][2], int *, int, int);
void func_00102B90(Dec2238 *, Pic2238 *, int, int, int, int, int, int, int, int, int, int);
void func_00102238(Dec2238 *dec, int x, int y, int macroblock_type, int motion_type, int PMV[2][2][2],
                   int mv_field_sel[2][2], int dmvector[2])
{
    int bottom;
    int dstParity = 1;
    int average = 0;
    int DMV[2][2];
    Pic2238 *refs[2][2];

    dec->spr[dec->mb_buffer].pred_count = 0;
    if ((macroblock_type & 8) || dec->picture_coding_type == 2) {
        if (dec->picture_structure == 3) {
            if (motion_type == 2 || !(macroblock_type & 8)) {
                func_00102B90(dec, dec->slots[0].ref_image, 0, 0, 0, 16, x, y, PMV[0][0][0], PMV[0][0][1], 0,
                              0);
            } else if (motion_type == 1) {
                func_00102B90(dec, dec->slots[0].ref_image, mv_field_sel[0][0], 0, 0, 8, x, y, PMV[0][0][0],
                              PMV[0][0][1] >> 1, 1, 0);
                func_00102B90(dec, dec->slots[0].ref_image, mv_field_sel[1][0], 1, 0, 8, x, y, PMV[1][0][0],
                              PMV[1][0][1] >> 1, 1, 0);
            } else if (motion_type == 3) {
                func_001020B0(dec, DMV, dmvector, PMV[0][0][0], PMV[0][0][1] >> 1);
                func_00102B90(dec, dec->slots[0].ref_image, 0, 0, 0, 8, x, y, PMV[0][0][0], PMV[0][0][1] >> 1,
                              1, 0);
                func_00102B90(dec, dec->slots[0].ref_image, 1, 0, 0, 8, x, y, DMV[0][0], DMV[0][1], 1, 1);
                func_00102B90(dec, dec->slots[0].ref_image, 1, 1, 0, 8, x, y, PMV[0][0][0], PMV[0][0][1] >> 1,
                              1, 0);
                func_00102B90(dec, dec->slots[0].ref_image, 0, 1, 0, 8, x, y, DMV[1][0], DMV[1][1], 1, 1);
            } else {
                func_00109790(dec, D_004143F8, motion_type);
            }
        } else {
            refs[0][0] = dec->slots[1].ref_image;
            refs[0][1] = dec->slots[2].ref_image;
            refs[1][0] = dec->slots[1].prev_image;
            refs[1][1] = dec->slots[2].prev_image;
            bottom = dec->picture_structure == 2;
            if (dec->picture_coding_type == 2 && dec->second_field && bottom != mv_field_sel[0][0]) {
                dstParity = 1;
            } else {
                dstParity = 0;
            }
            if (motion_type == 1 || !(macroblock_type & 8)) {
                func_00102B90(dec, refs[dstParity][mv_field_sel[0][0]], 0, 0, 0, 16, x, y, PMV[0][0][0],
                              PMV[0][0][1], 0, 0);
            } else if (motion_type == 2) {
                func_00102B90(dec, refs[dstParity][mv_field_sel[0][0]], 0, 0, 0, 8, x, y, PMV[0][0][0],
                              PMV[0][0][1], 0, 0);
                if (dec->picture_coding_type == 2 && dec->second_field && bottom != mv_field_sel[1][0]) {
                    dstParity = 1;
                } else {
                    dstParity = 0;
                }
                func_00102B90(dec, refs[dstParity][mv_field_sel[1][0]], 0, 0, 8, 8, x, y, PMV[1][0][0],
                              PMV[1][0][1], 0, 0);
            } else if (motion_type == 3) {
                if (dec->second_field) {
                    dstParity = 1;
                } else {
                    dstParity = 0;
                }
                func_001020B0(dec, DMV, dmvector, PMV[0][0][0], PMV[0][0][1]);
                func_00102B90(dec, refs[0][bottom], 0, 0, 0, 16, x, y, PMV[0][0][0], PMV[0][0][1], 0, 0);
                func_00102B90(dec, refs[dstParity][!bottom], 0, 0, 0, 16, x, y, DMV[0][0], DMV[0][1], 0, 1);
            } else {
                func_00109790(dec, D_00414418, motion_type);
            }
        }
        average = 1;
    }
    if (macroblock_type & 4) {
        if (dec->picture_structure == 3) {
            dstParity = 1;
            if (motion_type == 2) {
                func_00102B90(dec, dec->slots[0].prev_image, 0, 0, 0, 16, x, y, PMV[0][1][0], PMV[0][1][1], 0,
                              average);
            } else {
                func_00102B90(dec, dec->slots[0].prev_image, mv_field_sel[0][1], 0, 0, 8, x, y, PMV[0][1][0],
                              PMV[0][1][1] >> 1, dstParity, average);
                func_00102B90(dec, dec->slots[0].prev_image, mv_field_sel[1][1], 1, 0, 8, x, y, PMV[1][1][0],
                              PMV[1][1][1] >> 1, dstParity, average);
            }
        } else if (motion_type == 1) {
            func_00102B90(dec, mv_field_sel[0][1] ? dec->slots[2].prev_image : dec->slots[1].prev_image, 0, 0,
                          0, 16, x, y, PMV[0][1][0], PMV[0][1][1], 0, average);
        } else if (motion_type == 2) {
            func_00102B90(dec, mv_field_sel[0][1] ? dec->slots[2].prev_image : dec->slots[1].prev_image, 0, 0,
                          0, 8, x, y, PMV[0][1][0], PMV[0][1][1], 0, average);
            func_00102B90(dec, mv_field_sel[1][1] ? dec->slots[2].prev_image : dec->slots[1].prev_image, 0, 0,
                          8, 8, x, y, PMV[1][1][0], PMV[1][1][1], 0, average);
        } else {
            func_00109790(dec, D_00414438, motion_type);
        }
    }
}
