/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx.c;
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
void func_00153988(void);
void func_001539A0(void);
enum AdxAmpStat { ADXAMP_STAT_STOP = 0, ADXAMP_STAT_EXEC = 2 };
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
extern AdxAmpObj D_003B7360[16];
AdxAmpObj *func_0014FA50(int maxnch, SfdSj **sji, SfdSj **sjo)
{
    AdxAmpObj *amp;
    int i;
    int ch;
    for (i = 0; i < 16; i++) {
        if (D_003B7360[i].used == 0) {
            break;
        }
    }
    if (i == 16) {
        return 0;
    }
    func_00153988();
    amp = &D_003B7360[i];
    amp->maxnch = maxnch;
    for (ch = 0; ch < maxnch; ch++) {
        amp->nsmpl[ch] = 0;
        amp->sji[ch] = sji[ch];
        amp->sjo[ch] = sjo[ch];
    }
    amp->sfreq = 44100;
    amp->stat = ADXAMP_STAT_STOP;
    amp->nfrm = 0;
    amp->frmlen = 0.1f;
    amp->nch = maxnch;
    amp->frmprd = 0.1f;
    amp->used = 1;
    func_001539A0();
    return amp;
}
