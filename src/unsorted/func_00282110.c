/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/menu/mn_charasel.c;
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
typedef unsigned long u64;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
#ifndef MENU_MN_CSSUBSTAT_H
#define MENU_MN_CSSUBSTAT_H
typedef enum CsSubFlag {
    CSSUB_OFF,
    CSSUB_ON
} CsSubFlag;
#endif
extern void *g_mode_reset_word_004283B0;
extern void func_00281EC0(void);
extern s32 release_file_request(s32, s32);
extern void relocate_resource_graph(void *);
extern void dispatch_registered_resource_format(void *);
extern void func_0027FAC0(void *);
extern s32 func_00304660(s8, s8, u64, s8, s32, s32, s16, void *, void *);
extern void sample_render_track_c_from_segment_chain(s32, void *, s32, f32);
extern void func_00304550(s32, f32, f32);
void func_00282110(u8 *a0) {
    f32 loc[8];
    u8 *v1;
    u8 *s2;
    u8 *s1;
    u8 *s0;

    s0 = g_mode_reset_word_004283B0;
    s1 = *(u8 **)(a0 + 0x30);
    s2 = a0;
    if (*(void **)(s0 + 0xC) == NULL) {
        if (*(s16 *)(*(u8 **)(s0 + 4) + 4) != 3) {
            return;
        }
        *(void **)(s0 + 8) = *(void **)(*(u8 **)(s0 + 0) + 0x54);
        *(void **)(*(u8 **)(s0 + 0) + 0x54) = NULL;
        release_file_request(*(s32 *)(s0 + 0), 0);
        *(void **)(s0 + 0) = NULL;
        *(void **)(s0 + 0xC) = *(void **)(*(u8 **)(s0 + 4) + 0x54);
        *(void **)(*(u8 **)(s0 + 4) + 0x54) = NULL;
        release_file_request(*(s32 *)(s0 + 4), 0);
        *(void **)(s0 + 4) = NULL;
        relocate_resource_graph(*(void **)(s0 + 8));
        dispatch_registered_resource_format(*(void **)(s0 + 0xC));
    }
    func_0027FAC0(s1);
    *(s32 *)(s1 + 0x28) = func_00304660(*(s8 *)(s1 + 0xA) + 0, *(u8 *)(s1 + 7) ? CSSUB_ON : CSSUB_OFF, *(u64 *)(s1 + 0x10), *(s8 *)(s1 + 4) + 0, *(s32 *)(s1 + 0x78), 0x2900, 0x3000, *(void **)(s0 + 8), *(void **)(s0 + 0xC));
    v1 = *(u8 **)(s1 + 0x38);
    if (v1 != NULL) {
        sample_render_track_c_from_segment_chain(*(s32 *)v1, loc, -1, *(f32 *)(v1 + 0x10));
        if (*(s32 *)(s1 + 0x28) != 0) {
            func_00304550(*(s32 *)(s1 + 0x28), loc[0], 0.0f);
        }
    }
    *(s8 *)s1 = 3;
    *(f32 *)(s1 + 0x54) = 60.0f;
    *(s32 *)(s1 + 0x68) = 0;
    *(void **)(s2 + 0x1C) = (func_00281EC0 == NULL) ? NULL : (void *)func_00281EC0;
}
