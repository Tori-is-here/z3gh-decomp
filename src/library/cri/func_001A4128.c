/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s32 f0[9];
    s32 f24;
    s32 pad[2];
    s32 f30;
} SfxObj;
extern s32 D_003DEC20;
extern char D_0041F4F0[];
extern char D_0041F520[];
extern char D_0041F540[];
SfxObj *func_001A4240(void);
s32 func_001A4330(s32, s32, s32);
void func_001A4390(s32, s32, char *);
void func_001A4290(SfxObj *, s32, s32);
s32 func_001A4A90(void);
s32 func_001A3748(void);
void func_001A4340(SfxObj *);
SfxObj *func_001A4128(s32 a0, s32 a1, s32 a2, s32 a3)
{
    SfxObj *e;
    s32 v;
    s32 w;

    e = func_001A4240();
    if (e == 0) {
        return 0;
    }
    if (func_001A4330(a1, a2, a3) != 1) {
        func_001A4390(0, 0, D_0041F4F0);
        return 0;
    }
    func_001A4290(e, a0, a1);
    v = func_001A4A90();
    if (v == 0) {
        func_001A4390(0, 0, D_0041F520);
        func_001A4340(e);
        return 0;
    }
    e->f24 = v;
    w = func_001A3748();
    if (w == 0) {
        func_001A4390(0, 0, D_0041F540);
        func_001A4340(e);
        return 0;
    }
    e->f30 = w;
    D_003DEC20++;
    return e;
}
