/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001554B8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* ADXF_Seek: from https://github.com/new-coke/rez-decomp (src/cri/adxf.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

typedef struct SjObj SjObj;
typedef struct {
    char pad_00[12];
    void (*destroy)(SjObj *sj);
    void *(*get_uuid)(SjObj *sj);
    void (*reset)(SjObj *sj);
    void (*getchunk)(SjObj *sj, int id, int nbyte, void *ck);
    void (*ungetchunk)(SjObj *sj, int id, void *ck);
    void (*putchunk)(SjObj *sj, int id, void *ck);
    int (*getnum)(SjObj *sj, int id);
    int (*is_get_chunk)(SjObj *sj, int id, int nbyte, int *rbyte);
    void (*set_error_cb)(SjObj *sj, void *fn, void *obj);
} SjIf;
struct SjObj {
    SjIf *vtbl;
};
typedef struct {
    signed char used;
    signed char stat;
    signed char sjflag;
    char pad_03[1];
    void *stm;
    SjObj *sj;
    int fsize_sct;
    int fsize_byte;
    int cursct;
    int rqsct;
    int rqnsct;
    int nreadsct;
    void *buf;
    int bufsize;
    int maxsct;
    int ofst;
    char pad_34[260];
} AdxfObj;
struct SjObj;
void ADXERR_CallErrFunc1(const char *msg);
int ADXF_Stop(AdxfObj *adxf);
void func_001559C8(int ptid, int kind, int target, int param, int extra);
extern char D_00418058[];
extern char D_00418030[];
int ADXF_Seek(AdxfObj *adxf, int pos, int type)
{
    func_001559C8(6, 0, (int)adxf, pos, type);
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_00418030);
        return -3;
    }
    if (adxf->stat == 2)
        ADXF_Stop(adxf);
    if (type == 0) {
        adxf->cursct = pos;
    } else if (type == 1) {
        adxf->cursct = adxf->cursct + pos;
    } else if (type == 2) {
        adxf->cursct = adxf->fsize_sct + pos;
    } else {
        ADXERR_CallErrFunc1(D_00418058);
        return -3;
    }
    if (adxf->cursct < 0)
        adxf->cursct = 0;
    else if (adxf->cursct > adxf->fsize_sct)
        adxf->cursct = adxf->fsize_sct;
    func_001559C8(6, 1, (int)adxf, pos, type);
    return adxf->cursct;
}
