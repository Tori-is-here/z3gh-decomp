/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sj.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    char *data;
    int len;
} Ck_E470;
typedef struct {
    void *sj;
    int used;
    void *uuid;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    char *buf;
    int bsize;
    int xsize;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    void (*err_func)(void *, int);
    void *err_obj;
} Rbf_E470;
void *memcpy(void *, const void *, unsigned int);
void func_0016EF58(void);
void func_0016EF70(void);
void func_0016F8F0(Rbf_E470 *sjrbf, int id, Ck_E470 *ck)
{
    int temp_a2_4;
    int temp_a3;

    if ((ck->len <= 0) || (ck->data == 0)) {
        return;
    }
    if (id == 1) {
        temp_a3 = ck->data - sjrbf->buf;
        if (temp_a3 < sjrbf->xsize) {
            memcpy(sjrbf->buf + (sjrbf->bsize + temp_a3), ck->data,
                   (ck->len < sjrbf->xsize - temp_a3) ? ck->len : sjrbf->xsize - temp_a3);
        }
        temp_a3 = (ck->data - sjrbf->buf) + ck->len;
        if (sjrbf->bsize < temp_a3) {
            temp_a2_4 = (ck->len < temp_a3 - sjrbf->bsize) ? ck->len : temp_a3 - sjrbf->bsize;
            memcpy(sjrbf->buf, sjrbf->buf + (temp_a3 - temp_a2_4), temp_a2_4);
        }
        func_0016EF58();
        sjrbf->unkC += ck->len;
        sjrbf->unk34 += ck->len;
        func_0016EF70();
    } else if (id == 0) {
        func_0016EF58();
        sjrbf->unk10 += ck->len;
        sjrbf->unk2C += ck->len;
        func_0016EF70();
    } else {
        func_0016EF58();
        ck->len = 0;
        ck->data = 0;
        func_0016EF70();
        if (sjrbf->err_func != 0) {
            sjrbf->err_func(sjrbf->err_obj, -3);
        }
    }
}
