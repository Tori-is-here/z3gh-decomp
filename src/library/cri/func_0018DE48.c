/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s32 w[7];
} W7;
typedef struct Obj Obj;
typedef struct {
    void *f0;
    void *f4;
    void *f8;
    void (*fC)(Obj *);
} ObjVt;
struct Obj {
    ObjVt *vt;
};
extern W7 D_00444FD0;
s32 func_0019C5C0();
void func_0018DF78(void *);
s32 func_0018DF20(s32);
s32 func_0018DF40(s32);
void func_001A6280(void);
s32 func_0018DE48(u8 *a0)
{
    s32 *p;
    s32 h;
    Obj *o;

    p = *(s32 **)(a0 + 0x1CB4);
    h = p[0];
    o = (Obj *)p[1];
    if (h == 0) {
        return 0;
    }
    D_00444FD0 = *(W7 *)(p + 2);
    if (func_0019C5C0() != 1) {
        h = func_0018DF20(h);
    } else {
        func_0018DF78(a0);
        h = func_0018DF40(h);
    }
    o->vt->fC(o);
    func_001A6280();
    return h;
}
