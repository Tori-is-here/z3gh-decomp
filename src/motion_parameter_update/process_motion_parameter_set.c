/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sys/amMotion.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
typedef struct MotHdr {
    char pad[0x10];
    s32 n10;
    void *p14;
    s32 n18;
    void *p1C;
} MotHdr;
extern s32 g_motion_parameter_update_mode;
typedef struct MotSlot {
    s32 id;
    s32 pad4;
    f32 f8;
    f32 fC;
    char *p10;
} MotSlot;
typedef struct MotInst {
    MotHdr *hdr;
    MotHdr *model;
    char pad8[0x400];
    s32 x408;
    char pad40C[4];
    s32 x410;
    s32 x414;
    s32 n418;
    MotSlot slot0;
    char pad430[0xC];
    MotSlot slot1;
    char pad450[0xC];
    void *p45C;
    void *p460;
    char pad464[8];
    MotHdr *anim[16];
    s32 x4AC;
    s16 map[4][256];
} MotInst;
void process_motion_parameter_set(MotInst *, MotSlot *);
typedef struct Vec4 {
    f32 x, y, z, w;
} Vec4;
typedef struct MotSeq {
    s32 pad0;
    s32 n4;
    s32 n8;
    s32 nC;
} MotSeq;
typedef struct MotW {
    f32 f0;
    f32 f4;
} MotW;
extern MotSeq *D_00427F6C;
extern MotW **D_00427F68;
extern Vec4 D_003A7040;
extern void func_00142D30(Vec4 *, Vec4 *, void *, void *);
extern void func_0013D900(MotInst *, MotSlot *);
extern void sample_motion_parameter_in_range(MotInst *, MotSlot *);
void process_motion_parameter_set(MotInst *o, MotSlot *s) {
    Vec4 tmp __attribute__((aligned(16)));
    MotW *w;
    f32 f;
    s32 k;
    s32 h;
    char *p;

    if (s->f8 == s->fC) return;
    k = (u16)s->id;
    h = s->id >> 16;
    h = h - 1;
    D_00427F6C = (MotSeq *)((char *)o->anim[h]->p14 + k * 16);
    if ((f32)D_00427F6C->n8 - 1.0f <= s->f8) {
        func_0013D900(o, s);
    } else {
        sample_motion_parameter_in_range(o, s);
    }
    s->fC = s->f8;
    if (g_motion_parameter_update_mode) return;
    if (!D_00427F68) return;
    if (o->x4AC < 0) return;
    if (o->x410 < 0) return;
    if (D_00427F6C->n4 < 0) return;
    w = (MotW *)((char *)D_00427F68[o->x4AC] + D_00427F6C->n4 * 8);
    if (o->x414 & 8) {
        tmp = D_003A7040;
        func_00142D30(&tmp, &tmp, (char *)s->p10 + (o->x410 << 6), 0);
        f = 1.0f - ((1.0f - w->f4) * __s_abs(tmp.y));
        p = (char *)s->p10;
        *(f32 *)((o->x410 << 6) + (s32)p + 0x14) *= f;
    } else if (o->x414 & 4) {
        p = (char *)s->p10;
        *(f32 *)((o->x410 << 6) + (s32)p + 0x14) *= w->f4;
    }
}
