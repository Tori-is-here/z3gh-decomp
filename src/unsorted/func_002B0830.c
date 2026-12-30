/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/scr_func.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef signed int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
#ifndef BATTLE_SCRIPT_H
#define BATTLE_SCRIPT_H
#ifndef BATTLE_BATTLE_H
#define BATTLE_BATTLE_H
#endif
#endif
extern void memset_00125858(void *, s32, s32);
extern void func_002B7F30(s32);
extern u8 D_0055FA90[];
extern u8 D_0055FCE0[];
extern s32 D_0055FEC0[];
void func_002B0830(s32 a0)
{
    u8 *w;
    u8 *r;
    u8 *q;
    u8 *p;
    s32 i;
    i = 0;
    p = D_0055FA90 + a0 * 104;
    q = p;
    for (; i < 2; i++) {
        memset_00125858(q, 0, 0x34);
        q += 0x34;
    }

    memset_00125858(p, 0, 0x68);
    i = 0;
    r = D_0055FCE0 + a0 * 240;
    for (; i < 10; i++) {
        memset_00125858(r, 0, 0x18);
        r += 0x18;
    }

    w = (u8 *)D_0055FEC0;
    D_0055FEC0[0] = 0;
    *((s32 *)(w + 0xB0)) = 0;
    *((s32 *)(w + 0xB0)) = 0;
    *((s32 *)(w + 0xB4)) = 0;
    *((s32 *)(w + 0xB4)) = 0;
    *((s32 *)(w + 0xB8)) = 0;
    *((s32 *)(w + 0xB8)) = 0;
    *((s32 *)(w + 0xBC)) = 0;
    *((s32 *)(w + 0xBC)) = 0;
    *((s32 *)(w + 0xC0)) = 0;
    *((s32 *)(w + 0xC0)) = 0;
    *((s32 *)(w + 0xC4)) = 0;
    *((s32 *)(w + 0xC8)) = 0;
    *((s32 *)(w + 0xCC)) = 0;
    *((s32 *)(w + 0xD0)) = 0;
    *((s32 *)(w + 0xD4)) = 0;
    func_002B7F30(a0);
}
