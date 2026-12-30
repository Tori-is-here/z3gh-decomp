/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/a2d.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef signed int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
extern void build_render_record_from_timeline(s32 *, f32, s32 *);
extern s32 D_004282CC;
extern s32 *D_004282C4;
extern s32 D_004282C8;
extern u8 *D_004282C0;
typedef struct F4 { f32 v[4]; } F4;
typedef struct QuadA { s32 v[8]; } __attribute__((aligned(16))) QuadA;
extern s32 *D_004282A0;
extern s32 D_004282AC;
extern void *D_004282D4;
extern s32 D_004282E0;
extern s32 build_render_node_from_source(s32, f32);
extern s32 D_004282A4;
extern s32 D_004282D8;
static inline void A2d_PushFlags(s32 a0, s32 a1) {
    s32 *st = D_004282C4;

    D_004282C4 = st + 1;
    st[1] &= ~a0;
    st[1] |= a0;
    st[1] &= ~a1;
    D_004282CC += 1;
}
extern void memset_00125858();
s32 build_render_node_from_source(s32 a0, f32 f)
{
    s32 *s2;
    s32 s1;
    s32 *s0;
    u8 *top;
    s32 n;
    n = D_004282D8;
    s2 = ((s32 **)D_004282D4)[n];
    D_004282D8 = n + 1;
    if (n + 1 == D_004282E0) {
        D_004282D8 = 0;
    }
    memset_00125858(s2, 0, 0x40);
    if (a0 != 0) {
        if (((void *)((s32 *)a0)[2]) != 0) {
            s2[10] = build_render_node_from_source(((s32 *)a0)[2], f);
        }
        top = D_004282C0;
        D_004282C0 = top + 0x50;
        *((F4 *)(top + 0x50)) = *((F4 *)(top + 0x0));
        *((QuadA *)(top + 0x60)) = *((QuadA *)(top + 0x10));
        *((F4 *)(top + 0x80)) = *((F4 *)(top + 0x30));
        *((F4 *)(top + 0x90)) = *((F4 *)(top + 0x40));
        D_004282C8 += 1;
        A2d_PushFlags(0, -1);
        s1 = ((s32 *)a0)[4];
        s0 = ((s32 **)D_004282A0)[D_004282A4];
        D_004282A4 = D_004282A4 + 1;
        if (D_004282A4 == D_004282AC) {
            D_004282A4 = 0;
        }
        memset_00125858(s0, 0, 0x60);
        if (((void *)s1) != 0) {
            build_render_record_from_timeline((s32 *)s1, f, s0);
        }
        s2[12] = (s32)s0;
        s2[3] |= 2;
        s2[1] |= 1;
        s2[0] = a0;
        *((f32 *)(&s2[4])) = f;
        s2[5] = -1;
        if (((void *)((s32 *)a0)[1]) != 0) {
            s2[11] = build_render_node_from_source(((s32 *)a0)[1], f);
        }
        D_004282C8 -= 1;
        D_004282C0 -= 0x50;
        D_004282CC -= 1;
        D_004282C4 -= 1;
    }
    return (s32)s2;
}
