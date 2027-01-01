/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    int addr;
    int pitch;
    int height;
    int pad;
} SfxPlane_0A38;
typedef struct {
    int pad0;
    SfxPlane_0A38 plane[3];
} SfxFrame_0A38;
typedef struct {
    int used;
    int compo;
    int width;
    int height;
    unsigned char pad10[0x3C - 0x10];
    int tbl[4];
} SfxHn_0A38;
typedef struct {
    char *y;
    char *u;
    char *v;
    int ypitch;
    int upitch;
    int vpitch;
    void *rsv;
} CftYccPln_0A38;
typedef struct {
    int zfmt;
    int *base;
    int stride;
    int lines;
    int height;
    int width;
} CftImage_0A38;
int sfxcnv_CnvZbitToCft(int zbit);
void func_001A3A68(SfxHn_0A38 *hn, SfxFrame_0A38 *frm, int ptn);
void func_00172000(CftYccPln_0A38 *src, CftImage_0A38 *dst, int *tbl);
void func_00172008(CftYccPln_0A38 *src, CftImage_0A38 *dst, int *tbl);
void func_001A56F8(SfxHn_0A38 *hn, SfxFrame_0A38 *frm, int zbit, int arg)
{
    SfxPlane_0A38 *py = &frm->plane[0];
    SfxPlane_0A38 *pu = &frm->plane[1];
    SfxPlane_0A38 *pv = &frm->plane[2];
    CftYccPln_0A38 src;
    CftImage_0A38 dst;
    int pitch;
    int height;
    int ofs;

    src.rsv = 0;
    ofs = py->pitch * py->height / 2;
    src.y = (char *)py->addr + ofs;
    src.u = (char *)pu->addr + ofs / 2;
    src.v = (char *)pv->addr + ofs / 2;
    src.ypitch = py->pitch;
    src.upitch = pu->pitch;
    src.vpitch = pv->pitch;
    if (hn->width == 0)
        pitch = py->pitch;
    else
        pitch = hn->width;
    if (hn->height == 0)
        height = py->height / 2;
    else
        height = hn->height;
    dst.zfmt = sfxcnv_CnvZbitToCft(zbit);
    dst.base = (int *)arg;
    dst.stride = pitch;
    dst.lines = height;
    dst.height = py->pitch;
    dst.width = py->height / 2;
    switch (zbit) {
    case 16:
        func_001A3A68(hn, frm, 11);
        func_00172000(&src, &dst, (int *)hn->tbl[0]);
        break;
    case 32:
        func_001A3A68(hn, frm, 13);
        func_00172008(&src, &dst, (int *)hn->tbl[0]);
        break;
    }
}
