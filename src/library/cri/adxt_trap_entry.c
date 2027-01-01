/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_0015EFB0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_0032C048: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/0032bf90.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

typedef signed char Sint8;
typedef int Sint32;
typedef struct SjChunk {
    Sint8 *data;
    Sint32 len;
} SjChunk;
typedef struct SjObj SjObj;
typedef struct SjIf {
    void *obj;
    void (*addRef)(SjObj *sj);
    void (*release)(SjObj *sj);
    void (*destroy)(SjObj *sj);
    void *(*getUuid)(SjObj *sj);
    void (*reset)(SjObj *sj);
    void (*getChunk)(SjObj *sj, int id, int len, SjChunk *ck);
    void (*ungetChunk)(SjObj *sj, int id, SjChunk *ck);
    void (*putChunk)(SjObj *sj, int id, SjChunk *ck);
    int (*getNumData)(SjObj *sj, int id);
} SjIf;
struct SjObj {
    SjIf *vt;
};
extern int func_0015B308(void *sj);
extern int func_0015B320(void *sj);
extern int func_0015B350(void *sj);
extern void func_0015B4F0(void *sj);
extern void func_0015B100(void *sj, int v);
extern void func_0015B1E8(void *sj, int v);
extern void func_0015B1F8(void *sj, int v);
extern void func_0015B208(void *sj, int v);
extern void ADXERR_CallErrFunc1(const char *msg);
extern char D_004196E0[];
void adxt_trap_entry(char *self)
{
    void *sj = *(void **)(self + 4);
    SjObj *in = *(SjObj **)(self + 0x14);
    int top = func_0015B308(sj);
    int size = func_0015B320(sj);
    int end = func_0015B350(sj);
    int len;
    SjChunk ck;
    if ((*(signed char *)(self + 2) == 2 || *(signed char *)(self + 2) == 3) &&
        *(signed char *)(self + 0x6C) == 0) {
        func_0015B1E8(*(void **)(self + 4), -1);
        return;
    }
    in->vt->getChunk(in, 1, *(int *)(self + 0x50), &ck);
    if (ck.len < *(int *)(self + 0x50)) {
        ADXERR_CallErrFunc1(D_004196E0);
    }
    in->vt->putChunk(in, 0, &ck);
    func_0015B1F8(sj, 0);
    len = end - top;
    *(int *)(self + 0x90) = len;
    func_0015B1E8(sj, len);
    func_0015B208(sj, size);
    func_0015B100(sj, top);
    if (*(signed char *)(self + 2) == 2) {
        in->vt->reset(in);
        in->vt->getChunk(in, 1, size, &ck);
        in->vt->putChunk(in, 0, &ck);
    }
    func_0015B4F0(sj);
    *(int *)(self + 0x4C) += 1;
}
