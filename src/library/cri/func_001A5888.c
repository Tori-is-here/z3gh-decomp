/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    int addr;
    int pitch;
    int height;
    int pad12;
} SfxPlane_0BC8;
typedef struct {
    unsigned int frmfmt;
    SfxPlane_0BC8 plane[3];
} SfxFrame_0BC8;
typedef struct {
    int used;
    int compo;
    int width;
    int height;
    unsigned char pad10[0x3C - 0x10];
    int tbl[4];
} SfxHn_0BC8;
typedef struct SfxCnvTbl_0BC8 SfxCnvTbl_0BC8;
typedef enum {
    CFT_ZFMT_NONE_0BC8 = 0,
    CFT_ZFMT_Z16_0BC8 = 1,
    CFT_ZFMT_Z24_0BC8 = 2,
    CFT_ZFMT_Z32_0BC8 = 3
} CftZFmt_0BC8;
typedef struct {
    CftZFmt_0BC8 zfmt;
    int *base;
    int stride;
    int lines;
    int height;
    int width;
} CftImage_0BC8;
typedef struct {
    int addr;
    int pitch;
    int height;
    int mbPitch;
    int pad16[4];
} CftArgb8888mb_0BC8;
CftZFmt_0BC8 sfxcnv_CnvZbitToCft(int zbit);
void func_001A3A68(SfxCnvTbl_0BC8 *tbl, SfxFrame_0BC8 *frm, unsigned int compo);
void func_00172018(unsigned char **src, CftImage_0BC8 *img, int *table);
void func_001A5888(SfxHn_0BC8 *hn, SfxFrame_0BC8 *frm, int zbit, int arg)
{
    SfxPlane_0BC8 *pln = &frm->plane[0];
    int width = hn->width;
    int height = hn->height;
    CftArgb8888mb_0BC8 src;
    CftImage_0BC8 dst;
    int pitch;
    int lines;

    src.addr = pln->addr;
    src.pitch = pln->pitch;
    src.height = pln->height;
    src.mbPitch = 64;
    if (width == 0)
        pitch = pln->pitch;
    else
        pitch = width;
    if (height == 0)
        lines = pln->height / 2;
    else
        lines = height;
    dst.zfmt = sfxcnv_CnvZbitToCft(zbit);
    dst.base = (int *)arg;
    dst.stride = pitch;
    dst.lines = lines;
    dst.height = pln->pitch;
    dst.width = pln->height / 2;
    switch (zbit) {
    case 16:
        break;
    case 32:
        func_001A3A68((SfxCnvTbl_0BC8 *)hn, frm, 13);
        func_00172018((unsigned char **)&src, &dst, (int *)hn->tbl[0]);
        break;
    }
}
