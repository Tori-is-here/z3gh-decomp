/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_old_002FAFF0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
typedef struct Ent2FAFF0 {
    s32 f0;
    s8 f4;
    char pad5[0x7];
    f32 fC;
    f32 f10;
} Ent2FAFF0;
typedef struct Task2FAFF0 {
    char pad0[0x1C];
    void (*f1C)(struct Task2FAFF0 *);
    char pad20[0x10];
    s32 f30;
    s32 f34;
    f32 f38;
    f32 f3C;
    f32 f40;
    s32 f44;
    Ent2FAFF0 *f48;
} Task2FAFF0;
typedef struct Vec4_old_002FAFF0 {
    f32 x, y, z, w;
} Vec4_old_002FAFF0;
typedef struct Pv28 {
    f32 f0, f4, f8, fC, f10, f14, f18;
} Pv28;
typedef struct V16_old_002FAFF0 {
    s32 v[4];
} __attribute__((aligned(16))) V16_old_002FAFF0;
extern s16 D_00422B80[];
extern Pv28 D_0040EB40[];
extern f32 D_00427980;
extern u8 g_mode_vu_render_state_context_003A7000[];
extern void push_vu_register_state(void *);
extern void fill_default_view_projection_parameters(void *);
extern void configure_view_projection_state(void *, f32, f32);
extern void transform_four_vectors_with_two_global_matrices(s32);
extern void func_001347C0(s32);
extern void set_render_source_vector(void *);
extern void func_old_0029D740(void *);
extern void mask_and_set_render_feature_flags(s32, s32);
extern void compose_vu_translation_from_three_axes(f32, f32, f32);
extern void func_002A4150(void *, f32);
extern void pop_vu_register_states(s32);
extern void func_00134600(s32, s32);
extern void update_derived_render_direction();
void func_00306070(Task2FAFF0 *t)
{
    V16_old_002FAFF0 buf[6];
    if (!t) {
        return;
    }
    push_vu_register_state(g_mode_vu_render_state_context_003A7000);
    fill_default_view_projection_parameters(buf);
    configure_view_projection_state(buf, 0.0f, 0.0f);
    transform_four_vectors_with_two_global_matrices(0);
    func_001347C0(0);
    {
        Pv28 *s1 = &D_0040EB40[D_00422B80[*((s32 *)(*((char **)t) + 0xC))]];
        Vec4_old_002FAFF0 vec = {0};
        Vec4_old_002FAFF0 v2;
        vec.x = s1->f10;
        vec.y = s1->f14;
        vec.z = s1->f18;
        set_render_source_vector(&vec);
        v2.x = 0.0f;
        update_derived_render_direction(0);
        v2.y = 0.0f;
        v2.z = 1.0f;
        v2.w = 1.0f;
        D_00427980 = s1->fC;
        mask_and_set_render_feature_flags(-1, 4);
        compose_vu_translation_from_three_axes(0.0f, 0.0f, D_0040EB40[D_00422B80[*((s32 *)(*((char **)t) + 0xC))]].f8);
        func_002A4150(t, 1.0f);
        pop_vu_register_states(1);
        func_00134600(0, 0);
    }
}
