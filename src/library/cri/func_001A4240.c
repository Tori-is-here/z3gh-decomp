/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct SfxChunk {
    int valid;
    char *data;
    int size;
} SfxChunk;
typedef void (*SfxZCbFn)(unsigned int *, unsigned int *, float, float);
typedef struct SfxZHn {
    int used;
    int zbit;
    SfxChunk info;
    int pad20;
    SfxChunk hdr;
    int pad36;
    SfxChunk vfrm;
    int pad52[2];
    float zmin;
    float zmax;
    SfxZCbFn cbfn;
    int cbarg;
} SfxZHn;
typedef struct SfxHn {
    int used;
    int compo;
    int fxtype;
    int width;
    int height;
    int unitWidth;
    SfxChunk zinf;
    int pad36;
    SfxZHn *zhn;
    int zscale;
    int zoffset;
    void *ahn;
    int colAdj;
    int tblPtn;
    int tbl[4];
    int pad80[2];
    int work;
    int wksize;
    int sud[2];
    int splitField;
    int progOut;
    int pad112;
    int cnvBottomUp;
    int padEnd[6];
} SfxHn;
typedef void (*SfxErrFn)(void *obj, char *msg);
typedef struct SfxCbSlot {
    SfxErrFn fn;
    void *obj;
    int count;
} SfxCbSlot;
typedef struct SfxLib {
    int nhn;
    int maxhn;
    SfxCbSlot err;
    int ccirFx;
    SfxHn hn[8];
    int pad984[4];
} SfxLib;
extern SfxLib D_003DEC20;
SfxHn *func_001A4240(void)
{
    int maxhn = D_003DEC20.maxhn;
    SfxHn *tbl = D_003DEC20.hn;
    volatile SfxHn *hn;
    int i;
    for (i = 0; i < maxhn; i++) {
        hn = &tbl[i];
        if (hn->used == 0) {
            return (SfxHn *)hn;
        }
    }
    return 0;
}
