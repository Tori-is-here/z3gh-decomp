/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern char D_0041F5F0[];
extern char D_0041F5F8[];
extern char D_0041F628[];
s32 func_001A3FE0(s32 *, char *);
s32 func_001A5518(s32);
void func_001A4390(void *, s32 *, char *);
void func_001A5888(void *, s32 *, s32, s32);
void func_001A56F8(void *, s32 *, s32, s32);
void func_001A55C8(u8 *a0, s32 *a1, s32 a2, s32 a3)
{
    if (*(s32 *)(a0 + 4) == 0) {
        *(s32 *)(a0 + 4) = func_001A3FE0(a1, D_0041F5F0);
    }
    if (func_001A5518(*(s32 *)(a0 + 0x24)) != 1) {
        func_001A4390(a0, a1, D_0041F5F8);
        return;
    }
    switch ((u32)*a1) {
    case 3:
        func_001A56F8(a0, a1, a2, a3);
        return;
    case 2:
        func_001A5888(a0, a1, a2, a3);
        return;
    case 1:
        break;
    }
    func_001A4390(a0, a1, D_0041F628);
}
