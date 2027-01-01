/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s32 f0[9];
    s32 f24;
} SfxO3;
extern char D_0041F418[];
s32 func_001A5518(s32);
void func_001A4390(SfxO3 *, s32, char *);
void func_001A3CB0(SfxO3 *, s32);
void func_001A3E30(SfxO3 *o, s32 a1)
{
    if (func_001A5518(o->f24) != 1) {
        func_001A4390(o, a1, D_0041F418);
        return;
    }
    func_001A3CB0(o, a1);
}
