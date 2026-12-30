/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/char_disp.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
typedef struct DbVec { f32 x, y, z, w; } DbVec;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s8 D_00428074;
extern void set_render_scalar_value(f32);
extern void func_001CB900(s32, s32);
extern void set_resource_translation_context(s32, s32);
extern s32 get_render_feature_flags(void);
extern DbVec *get_render_parameter_block(void);
extern void set_render_alpha_factor(f32);
extern void exchange_render_packed_color_word(u32);
extern void update_render_state_words(s32, s32, s32, s32, s32);
extern void process_resource_transform_object(s32);
extern void func_0012FD00(void);
void func_002A4150(u8 *s1, f32 rate) {
    DbVec *c;
    f32 k;

    if (s1 != 0) {
        g_mode_render_context_reset_word_00427EB8 = 0;
        if (*(s32 *)s1 != 0) {
            if (D_00428074 != 3) {
                k = 1.0f;
            } else {
                k = 1.2f;
            }
            set_render_scalar_value(rate * k);
            func_001CB900(*(s32 *)s1, 1);
        } else if (*(s32 *)(s1 + 0x260) != 0) {
            set_resource_translation_context(*(s32 *)(s1 + 0x2A8), 0x16B1100);
            if (get_render_feature_flags() & 2) {
                c = get_render_parameter_block();
                set_render_alpha_factor(c->w);
                exchange_render_packed_color_word(((u32)(255.0f * c->z) << 16) | ((u32)(255.0f * c->y) << 8) | (u32)(255.0f * c->x));
                update_render_state_words(0x8000, 0, 0, 0x8000, 0);
            }
            process_resource_transform_object(*(s32 *)(s1 + 0x260));
            if (get_render_feature_flags() & 2) {
                update_render_state_words(0, 0x8000, 0, 0, 0);
                set_render_alpha_factor(0.0f);
            }
        }
        func_0012FD00();
    }
}
