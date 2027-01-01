#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vector;

typedef union Color {
    f32 v[4];
    u128 q;
} Color;

extern u8 *D_00427A04;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(void *, s32);
extern void func_00137320(s32, s32, void *, s32, s32, s32);
extern void append_render_packet_record(s32, s32);
extern void append_vu_render_record(void *, void *);
extern void flush_render_packet_batch(void);

/* Draws the end piece of a player's gauge, mirrored for the second player. */
void func_0025AAA0(f32 length, s32 unused, s32 side, s32 color)
{
    u8 *base = D_00427A04;
    u32 mode = 0x40008934;
    Vector positions[2] = {{117.0f, 411.0f, 0.0f, 1.0f}, {481.0f, 411.0f, 0.0f, 1.0f}};
    Color colors[3] = {{0.0f, 1.0f, 1.0f, 1.0f}, {1.0f, 1.0f, 0.0f, 1.0f}, {1.0f, 0.32f, 0.32f, 1.0f}};
    s32 values[3] = {0xFFFF80, 0xFFFF00, 0xFF};
    s32 registers[3] = {0x50, 0x50, 0x1E};
    Color point;
    Color uv;

    vu_clear(&point);
    vu_clear(&uv);
    uv.v[2] = 1.0f;
    if (color > 2 ? 1 : 0)
        color = 2;
    g_mode_render_context_reset_word_00427EB8 = 0;
    set_resource_translation_context(*(void **)(base + 0x10EC), 0x4000000);
    func_00137320(2, mode, &colors[color], 0xE, 0x44, 0);
    append_render_packet_record(values[color], registers[color]);
    if (side & 1) {
        f32 *to = point.v;
        to[0] = positions[1].x - length;
        uv.v[0] = 1.0f + length;
        uv.v[1] = 0.5f;
        to[1] = positions[1].y;
        append_vu_render_record(&point, &uv);
        to[0] += 9.0f;
        to[1] += 9.0f;
        uv.v[1] = 15.5f;
        append_vu_render_record(&point, &uv);
        to[0] = positions[1].x + 9.0f;
        uv.v[0] = 1.0f;
        append_vu_render_record(&point, &uv);
        to[0] = positions[1].x;
        to[1] = positions[1].y;
        uv.v[1] = 0.5f;
        append_vu_render_record(&point, &uv);
    } else {
        point.v[0] = positions[0].x;
        uv.v[0] = 1.0f;
        uv.v[1] = 0.5f;
        point.v[1] = positions[0].y;
        append_vu_render_record(&point, &uv);
        point.v[0] -= 9.0f;
        point.v[1] += 9.0f;
        uv.v[1] = 15.5f;
        append_vu_render_record(&point, &uv);
        point.v[0] += length;
        uv.v[0] += length;
        append_vu_render_record(&point, &uv);
        point.v[0] = positions[0].x + length;
        point.v[1] = positions[0].y;
        uv.v[1] = 0.5f;
        append_vu_render_record(&point, &uv);
    }
    flush_render_packet_batch();
}
