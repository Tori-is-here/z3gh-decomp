/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_0014E8F8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct SfdSj SfdSj;
typedef struct SfdSjChunk {
    char *data;
    int len;
} SfdSjChunk;
typedef struct SfdSjVtbl {
    void *queryInterface;
    void *addRef;
    void *release;
    void (*destroy)(SfdSj *sj);
    int (*getUuid)(SfdSj *sj);
    void (*reset)(SfdSj *sj);
    void (*getChunk)(SfdSj *sj, int id, int n, SfdSjChunk *ck);
    void (*ungetChunk)(SfdSj *sj, int id, SfdSjChunk *ck);
    void (*putChunk)(SfdSj *sj, int id, SfdSjChunk *ck);
    int (*getNumData)(SfdSj *sj, int id);
} SfdSjVtbl;
struct SfdSj {
    SfdSjVtbl *vtbl;
};
typedef struct AdxAmpObj AdxAmpObj;
typedef struct AdxAmpObj {
    signed char used;
    signed char stat;
    signed char maxnch;
    char rsrv;
    SfdSj *sji[2];
    SfdSj *sjo[2];
    int nsmpl[2];
    int nch;
    int sfreq;
    float frmlen;
    float frmprd;
    int nfrm;
} AdxAmpObj;
void func_0014FD80(AdxAmpObj *amp)
{
    SfdSjChunk ck;
    SfdSjChunk rec;
    short *sample;
    int *out;
    int ch;
    int frm;
    int navail;
    int nroom;
    int n;
    int got;
    int count;
    int peak;
    int value;
    int i;
    int k;
    frm = (int)(amp->sfreq * amp->frmlen);
    for (ch = 0; ch < amp->nch; ch++) {
        navail = amp->sji[ch]->vtbl->getNumData(amp->sji[ch], 1) / 2 / frm;
        nroom = amp->sjo[ch]->vtbl->getNumData(amp->sjo[ch], 0) / 16;
        n = navail < nroom ? navail : nroom;
        for (i = 0; i < n; i++) {
            peak = 0;
            for (got = 0; got < frm; got += count) {
                amp->sji[ch]->vtbl->getChunk(amp->sji[ch], 1, (frm - got) * 2, &ck);
                count = ck.len / 2;
                for (sample = (short *)ck.data, k = 0; k < count; k++, sample++) {
                    value = *sample;
                    if (value < 0) {
                        value = -value;
                    }
                    if (peak < value) {
                        peak = value;
                    }
                }
                amp->sji[ch]->vtbl->putChunk(amp->sji[ch], 0, &ck);
            }
            amp->sjo[ch]->vtbl->getChunk(amp->sjo[ch], 0, 16, &rec);
            if (rec.len == 0) {
                for (;;) {
                }
            }
            out = (int *)rec.data;
            out[0] = peak;
            out[1] = amp->nsmpl[ch];
            out[2] = amp->sfreq;
            out[3] = frm;
            amp->sjo[ch]->vtbl->putChunk(amp->sjo[ch], 1, &rec);
            amp->nsmpl[ch] += frm;
            amp->nfrm++;
        }
    }
}
