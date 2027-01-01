/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sfbuf_PeekChunk: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/0034c588.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

typedef unsigned char Uint8;
typedef int Sint32;
typedef struct _sj_obj {
    struct _sj_vtbl *vtbl;
} SJ_OBJ, *SJ;
typedef struct {
    Uint8 *data;
    Sint32 len;
} SJCK;
struct _sj_vtbl {
    void (*QueryInterface)();
    void (*AddRef)();
    void (*Release)();
    void (*Destroy)();
    void *(*GetUuid)();
    void (*Reset)();
    void (*GetChunk)(SJ, Sint32, Sint32, SJCK *);
    void (*UngetChunk)(SJ, Sint32, SJCK *);
    void (*PutChunk)();
    Sint32 (*GetNumData)(SJ, Sint32);
    Sint32 (*IsGetChunk)();
    void (*EntryErrFunc)();
};
Sint32 func_0018F458(SJ sj, Sint32 type, SJCK *ck1, SJCK *ck2)
{
    Sint32 ndata;
    ndata = ((sj)->vtbl->GetNumData((sj), (type)));
    ((sj)->vtbl->GetChunk((sj), (type), (0x7FFFFFFF), (ck1)));
    if (ck1->len < ndata) {
        ((sj)->vtbl->GetChunk((sj), (type), (0x7FFFFFFF), (ck2)));
        ((sj)->vtbl->UngetChunk((sj), (type), (ck2)));
    } else {
        ck2->data = 0;
        ck2->len = 0;
    }
    ((sj)->vtbl->UngetChunk((sj), (type), (ck1)));
    return ndata;
}
