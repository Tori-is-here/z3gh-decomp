/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct SfdIf SfdIf;
typedef struct {
    void *f0;
    void *f4;
    void *f8;
    void (*fC)(SfdIf *);
} SfdIfVt;
struct SfdIf {
    SfdIfVt *vt;
};
typedef struct {
    s32 f0;
    s32 f4;
} SfdSlot;
typedef struct {
    s32 kind;
    u8 pad[0xC];
    SfdSlot s;
    u8 pad2[0x5C];
} SfdEnt74;
void func_0018EBC0(u8 *a0, s32 a1)
{
    SfdEnt74 *tbl = (SfdEnt74 *)(a0 + 0x1280);
    SfdEnt74 *e = &tbl[a1];
    SfdSlot *s = &e->s;
    SfdIf *o;
    if (e->kind == 5) {
        o = (SfdIf *)s->f4;
        if (o != 0) {
            o->vt->fC(o);
            s->f4 = 0;
        }
    }
}
