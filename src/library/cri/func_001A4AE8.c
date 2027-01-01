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
    int pad52[1];
    float zmin;
    float zmax;
    SfxZCbFn cbfn;
    int cbarg;
} SfxZHn;
typedef struct SfxZLib {
    int nhn;
    int zbufType;
    int maxhn;
    SfxZHn hn[8];
} SfxZLib;
extern SfxZLib D_003DF0C8;
SfxZHn *func_001A4AE8(void)
{
    int maxhn = D_003DF0C8.maxhn;
    SfxZHn *tbl = D_003DF0C8.hn;
    volatile SfxZHn *zhn;
    int i;
    for (i = 0; i < maxhn; i++) {
        zhn = &tbl[i];
        if (zhn->used == 0) {
            return (SfxZHn *)zhn;
        }
    }
    return 0;
}
