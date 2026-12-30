/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/char_acsr.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef signed long s64;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
#ifndef BATTLE_CHARACTER_H
#define BATTLE_CHARACTER_H
typedef struct Vec4 {
    f32 x, y, z, w;
} Vec4;
#endif
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
typedef struct ClothPt {
    Vec4 v[8];
} ClothPt;
typedef struct AcsrCloth {
      u8 unk00[0x54];
      ClothPt *pts;
      u8 unk58[0x60 - 0x58];
      s32 color;
      s32 color2;
      s32 unk68;
      s16 w;
      s16 h;
} AcsrCloth;
extern u8 g_mode_vu_render_state_context_003A7000[];
extern s64 D_003A6BC8[];
extern void set_render_dispatch_mode(s32);
extern void emit_render_packet_state(s32);
extern void flush_render_packet_batch(void);
extern void func_00135140(s32, s32, s32, s32, s64, s32);
extern void func_00136710(ClothPt *, Vec4 *, Vec4 *);
void draw_character_cloth_grid_configured_surface(AcsrCloth *c) {
    s32 w;
    s32 h;
    s32 n;
    s32 j;
    s32 i;
    s32 k;
    s32 mode;
    s32 color;
    ClothPt *p;
    if (c != 0) {
        w = c->w;
        h = c->h;
        n = (c->color2 >= 0 && D_003A6BC8[0] == 0x42) ? 2 : 1;
        push_vu_register_state(g_mode_vu_render_state_context_003A7000);
        set_render_dispatch_mode(1);
        for (k = 0; k < n; k++) {
            for (i = 0; i < h - 1; i++) {
                if (i != 0) {
                    emit_render_packet_state(-1);
                } else {
                    if (k == 0) {
                        mode = 0x425;
                        color = c->color;
                    } else {
                        mode = 0x1402C2D;
                        color = c->color2;
                    }
                    func_00135140(1, mode, 0, color, D_003A6BC8[0], 5);
                }
                for (j = 0; j < w; j++) {
                    p = &c->pts[j + c->w * i];
                    func_00136710(p, &p->v[2], &p->v[5]);
                    p = &c->pts[j + c->w * (i + 1)];
                    func_00136710(p, &p->v[2], &p->v[5]);
                }
            }
        }
        flush_render_packet_batch();
        set_render_dispatch_mode(0);
        pop_vu_register_states(1);
    }
}
