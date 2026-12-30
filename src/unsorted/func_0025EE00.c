/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_old_0025A130.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
typedef struct ScrObj {
    char pad0[0x34];
    s32 f34;
    char pad38[4];
    f32 f3C;
    f32 f40;
    f32 f44;
    char pad48[4];
    u16 f4C[2];
    f32 f50;
    f32 f54;
    f32 f58;
    f32 f5C;
    char pad60[4];
    s16 f64;
} ScrObj;
typedef struct SysDF0 {
    char pad0[0x1070];
    s16 f1070;
} SysDF0;
extern ScrObj *D_00543280[];
extern SysDF0 *D_00427A04;
extern s32 find_character_animation_scale_key_index();
s32 func_0025EE00(s32, f32, f32);
typedef struct ResTbl {
    char pad0[0x14];
    void **f14;
    char pad18[4];
    void **f1C;
} ResTbl;
typedef struct SysE60 {
    char pad0[0x10EC];
    void *f10EC;
    char pad10F0[4];
    ResTbl *f10F4;
} SysE60;
extern void *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 D_00427EB8;
extern void set_resource_translation_context(void *, s32);
extern void *build_render_node_from_source(void *, f32);
extern void func_001EA470(s32, s32, s32, s32, f32, f32);
extern void set_render_record_value(void *, s32, f32);
typedef struct A3Work2 {
    char pad0[0x2C];
    void *f2C[2];
} A3Work2;
typedef struct A3Work {
    A3Work2 *f0Task;
    char pad4[4];
    s32 f8;
    char padC[0xC];
    f32 f18[2];
    f32 f20[2];
    f32 f28[2];
    s16 f30[2];
    s16 f34[2];
} A3Work;
s32 func_0025EE00(s32 arg, f32 x, f32 z)
{
    SysE60 *sys = (SysE60 *)D_00427A04;
    A3Work *w;
    A3Work2 *w2;
    void *v;
    s32 n;
    if (D_00543280[0] == 0) {
        return 0;
    }
    w = (A3Work *)(((u8 *)D_00543280[0]) + 0x30);
    if (w->f30[arg] >= 3) {
        return 0;
    }
    if (arg == 0) {
        func_001EA470(1, 0x2B, 0, 0, 0.0f, 1.0f);
    } else {
        func_001EA470(1, 0x2C, 0, 0, 0.0f, 1.0f);
    }
    w->f20[arg] = x;
    w->f28[arg] = z;
    w->f30[arg] += 1;
    w->f8 |= (arg == 0) ? (1) : (2);
    w->f18[arg] = 0.0f;
    if (!(x < 100.0f)) {
        w2 = (A3Work2 *)(((u8 *)w->f0Task) + 0x30);
        D_004282F8 = (v = sys->f10EC);
        D_00428300 = (n = 0x4000000);
        D_004282FC = 0;
        set_resource_translation_context(v, 0x4000000);
        D_00427EB8 = 0;
        if (w2->f2C[arg] == 0) {
            s32 k = find_character_animation_scale_key_index(w->f34[arg]);
            void **t = sys->f10F4->f14;
            w2->f2C[arg] = build_render_node_from_source(t[k + 0x84], 0.0f);
        } else {
            set_render_record_value(w2->f2C[arg], 1, 0.0f);
        }
    }
    return 1;
}
