/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 D_0041F240[];
s32 func_001A3BF8(u8 *, s32);
void func_001A3CB0(u8 *, s32);
void func_001A3CD0(u8 *, s32);
void func_001A3CF0(u8 *, s32);
void func_001A3DC0(u8 *, s32);
void func_001A3DE0(u8 *, s32);
void func_001A3E00(u8 *, s32);
void func_001A3E18(u8 *, s32);
void func_001A4390(u8 *, s32, s32 *);
void sfxcnv_MakeTable(u8 *cnv, s32 tbl, s32 type)
{
    if (func_001A3BF8(cnv, type) != 1) {
        return;
    }
    *(s32 *)(cnv + 0x38) = type;
    switch (type) {
    case 11:
        func_001A3CB0(cnv, tbl);
        return;
    case 13:
        func_001A3CD0(cnv, tbl);
        return;
    case 2:
        func_001A3DC0(cnv, tbl);
        return;
    case 3:
        func_001A3DE0(cnv, tbl);
        return;
    case 21:
        func_001A3E00(cnv, tbl);
        return;
    case 22:
        func_001A3E18(cnv, tbl);
        return;
    case 1:
        func_001A3CF0(cnv, tbl);
        return;
    case 0:
    case 4:
    case 10:
    case 12:
    case 100:
    default:
        func_001A4390(cnv, tbl, D_0041F240);
        return;
    }
}
