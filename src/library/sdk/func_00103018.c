/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* _doMC: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/0039d398.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

int func_00109738(int m, int msg);
typedef struct MpegMcSet {
    int unk00;
    void *residual;
    char unk08[0x20];
    void (*predA[4])(void *arg);
    void (*predB[4])(void *arg);
    char argA[4][0x1C];
    char argB[4][0x1C];
    void *dst;
    int num;
    int intra;
    int unk134;
    int predict;
    int skipped;
} MpegMcSet;
typedef struct MpegMcState {
    char unk000[0x5A0];
    MpegMcSet mc[2];
    char unk820[0x10];
    void *pred;
} MpegMcState;
extern char D_00414480[];
void D_00104B28(void *dst, void *src);
void func_00104A38(void *dst, void *pred, void *residual);
void func_00103018(MpegMcState *s, int f)
{
    int i;

    if (s->mc[f].predict) {
        for (i = 0; i < s->mc[f].num; i++) {
            s->mc[f].predA[i](s->mc[f].argA[i]);
            s->mc[f].predB[i](s->mc[f].argB[i]);
        }
    }
    if (s->mc[f].intra && s->mc[f].skipped) {
        func_00109738((int)s, (int)D_00414480);
    }
    if (s->mc[f].intra) {
        D_00104B28(s->mc[f].dst, s->mc[f].residual);
    } else if (s->mc[f].skipped) {
        D_00104B28(s->mc[f].dst, s->pred);
    } else {
        func_00104A38(s->mc[f].dst, s->pred, s->mc[f].residual);
    }
}
