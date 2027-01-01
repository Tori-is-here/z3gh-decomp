/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/ps2rna.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

struct Sj_CA28;
typedef struct {
    char pad[0x24];
    int (*getnum)(struct Sj_CA28 *, int);
} SjVt_CA28;
typedef struct Sj_CA28 {
    SjVt_CA28 *vt;
} Sj_CA28;
typedef struct {
    int unk0;
    int unk4;
    int unk8;
} Psj_CA28;
typedef struct {
    signed char used;
    char pad1[3];
    int maxnch;
    Psj_CA28 *psj[2];
    int dtr[2];
    Sj_CA28 *sjo[2];
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    signed char unk30;
    signed char unk31;
    signed char num_chan;
    signed char unk33;
    char pad34[0x3C - 0x34];
    int out_vol;
    int unk40;
    int pan[2];
    int unk4C[2];
    int unk54;
    int unk58;
    signed char unk5C;
    signed char unk5D;
    signed char unk5E;
    signed char unk5F;
    char pad60[4];
} Rna_CA28;
extern Rna_CA28 D_003D2D20[16];
extern int D_003D08D0;
extern int D_003D08D8;
extern char D_0041C0D0[];
extern char D_0041C0F8[];
extern char D_0041C120[];
void *memset(void *, int, unsigned int);
int format_deci2_debug_output(const char *, ...);
Psj_CA28 *func_0016D4F8(void);
void func_0016D570(Psj_CA28 *);
int func_00167438(int, int *, int, int *, int);
int func_00166AB8(Sj_CA28 *, int);
void func_00166BA8(int);
Rna_CA28 *func_0016DEA8(Sj_CA28 **sjo, int maxnch)
{
    int snd_buf[4];
    int rcv_buf[1];
    Psj_CA28 *psj;
    int i;
    int j;
    int k;
    Rna_CA28 *rna;

    for (i = 0; i < 16; i++) {
        rna = &D_003D2D20[i];
        if (rna->used == 0) {
            break;
        }
    }
    if (i == 16) {
        return 0;
    }
    if (D_003D08D8 == 1 && D_003D08D0 <= 0) {
        rna->used = 1;
        return rna;
    }
    memset(rna, 0, sizeof(Rna_CA28));
    rna->maxnch = maxnch;
    for (i = 0; i < maxnch; i++) {
        psj = func_0016D4F8();
        rna->psj[i] = psj;
        if (psj == 0) {
            format_deci2_debug_output(D_0041C0D0);
            for (j = 0; j < maxnch; j++) {
                psj = rna->psj[j];
                if (psj != 0) {
                    func_0016D570(psj);
                }
            }
            return 0;
        }
    }
    snd_buf[0] = maxnch;
    snd_buf[1] = 0;
    for (i = 0; i < maxnch; i++) {
        snd_buf[2 + i] = rna->psj[i]->unk4;
    }
    rna->unk20 = func_00167438(8, snd_buf, 4, rcv_buf, 1);
    if (rna->unk20 == 0) {
        format_deci2_debug_output(D_0041C0F8);
        return 0;
    }
    for (i = 0; i < maxnch; i++) {
        rna->dtr[i] = func_00166AB8(sjo[i], rna->psj[i]->unk8);
        if (rna->dtr[i] == 0) {
            format_deci2_debug_output(D_0041C120);
            for (k = 0; k < maxnch; k++) {
                if (rna->dtr[k] != 0) {
                    func_00166BA8(rna->dtr[k]);
                }
                if (rna->unk20 != 0) {
                    snd_buf[0] = rna->unk20;
                    func_00167438(9, snd_buf, 1, 0, 0);
                }
                if (rna->psj[k] != 0) {
                    func_0016D570(rna->psj[k]);
                }
            }
            return 0;
        }
    }
    for (i = 0; i < maxnch; i++) {
        rna->sjo[i] = sjo[i];
    }
    rna->unk30 = 0;
    rna->unk31 = 0;
    rna->num_chan = maxnch;
    rna->unk33 = maxnch;
    rna->out_vol = 0;
    rna->unk40 = 0;
    rna->unk54 = 0;
    rna->unk58 = 0;
    rna->unk5F = 0;
    rna->unk5E = 0;
    for (i = 0; i < maxnch; i++) {
        rna->pan[i] = 0;
        rna->unk4C[i] = 0;
    }
    rna->unk5C = 0;
    rna->unk5D = 1;
    rna->unk24 = 0;
    rna->unk28 = sjo[0]->vt->getnum(sjo[0], 1) + sjo[0]->vt->getnum(sjo[0], 0);
    rna->unk2C = 0x4000;
    rna->used = 1;
    return rna;
}
