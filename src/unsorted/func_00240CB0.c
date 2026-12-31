#include "m2c_prelude.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Place {
    f32 x, y;
    s32 unknown_08, unknown_0C;
} Place;

typedef struct Area {
    f32 left, top, right, bottom;
} Area;

typedef struct Gauge {
    f32 width, height;
    s32 unknown_08, unknown_0C;
    Place places[4];
    Area areas[81];
    Vector colors[16];
} Gauge;

typedef struct Work {
    u8 unknown_0000[0x1110];
    void *picture;
} Work;

extern Work *D_00427A04;
extern Gauge D_00541CE0;
extern f32 D_00428280, D_00428284;
extern s32 D_00428308;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void emit_transformed_render_vertex(Vector *, Vector *, Vector *);
extern void flush_render_packet_batch(void);
extern void func_00137320(s32, s32, s32, s32, s32, s32);
extern void set_resource_translation_context(void *, s32);
extern u32 update_gs_display_mode(u32);

static inline void get(f32 *x, f32 *y)
{
    if (x)
        *x = D_00428280;
    if (y)
        *y = D_00428284;
}

void func_00240CB0(s32 side, s32 value, s32 kind)
{
    Work *work = D_00427A04;
    Vector *color;
    f32 x, y;
    f32 rate;
    f32 top;
    f32 bottom;
    f32 start;
    f32 end;
    f32 start_u;
    f32 end_u;
    Vector position;
    Vector coordinate;

    get(&x, &y);
    top = D_00541CE0.places[side].y + y;
    bottom = top + D_00541CE0.height;
    if (D_00428308 == 1)
        update_gs_display_mode(3);
    g_mode_render_context_reset_word_00427EB8 = 0;
    set_resource_translation_context(work->picture, 0x4010000);
    func_00137320(2, 0x40000836, 0, 0xB, 0x44, 0);
    rate = value / 1000.0f;
    color = &D_00541CE0.colors[kind];
    if (rate <= 0.0f)
        rate = 0.0f;
    if (!(rate < 1.0f))
        rate = 1.0f;
    if (rate == 0.0f)
        return;
    if (!(side & 1)) {
        start = D_00541CE0.places[side].x + x;
        start_u = 0.5f + D_00541CE0.areas[side].left;
        end = start + D_00541CE0.width * rate;
        end_u = start_u + rate * (D_00541CE0.areas[side].right - start_u);
        position.x = 6.0f + start;
        position.y = top;
        position.z = 0.0f;
        position.w = 1.0f;
        coordinate.x = 2.0f + start_u;
        coordinate.y = D_00541CE0.areas[side].top;
        coordinate.z = 1.0f;
        coordinate.w = 1.0f;
        emit_transformed_render_vertex(&position, color, &coordinate);
        position.x = start;
        position.y = bottom;
        position.z = 0.0f;
        position.w = 1.0f;
        coordinate.x = start_u;
        coordinate.y = D_00541CE0.areas[side].bottom;
        coordinate.z = 1.0f;
        coordinate.w = 1.0f;
        emit_transformed_render_vertex(&position, color, &coordinate);
        position.x = end;
        position.y = bottom;
        position.z = 0.0f;
        position.w = 1.0f;
        coordinate.x = end_u;
        coordinate.y = D_00541CE0.areas[side].bottom;
        coordinate.z = 1.0f;
        coordinate.w = 1.0f;
        emit_transformed_render_vertex(&position, color, &coordinate);
        position.x = 6.0f + end;
        position.y = top;
        position.z = 0.0f;
        position.w = 1.0f;
        coordinate.x = end_u;
        coordinate.y = D_00541CE0.areas[side].top;
        coordinate.z = 1.0f;
        coordinate.w = 1.0f;
        emit_transformed_render_vertex(&position, color, &coordinate);
    } else {
        start = D_00541CE0.places[side].x + x;
        start_u = 0.5f + D_00541CE0.areas[side].right;
        end = start - D_00541CE0.width * rate;
        end_u = start_u + rate * (D_00541CE0.areas[side].left - start_u);
        position.x = end - 6.0f;
        position.y = top;
        position.z = 0.0f;
        position.w = 1.0f;
        coordinate.x = end_u;
        coordinate.y = D_00541CE0.areas[side].top;
        coordinate.z = 1.0f;
        coordinate.w = 1.0f;
        emit_transformed_render_vertex(&position, color, &coordinate);
        position.x = end;
        position.y = bottom;
        position.z = 0.0f;
        position.w = 1.0f;
        coordinate.x = end_u;
        coordinate.y = D_00541CE0.areas[side].bottom;
        coordinate.z = 1.0f;
        coordinate.w = 1.0f;
        emit_transformed_render_vertex(&position, color, &coordinate);
        position.x = start;
        position.y = bottom;
        position.z = 0.0f;
        position.w = 1.0f;
        coordinate.x = start_u;
        coordinate.y = D_00541CE0.areas[side].bottom;
        coordinate.z = 1.0f;
        coordinate.w = 1.0f;
        emit_transformed_render_vertex(&position, color, &coordinate);
        position.x = start - 6.0f;
        position.y = top;
        position.z = 0.0f;
        position.w = 1.0f;
        coordinate.x = 2.0f + start_u;
        coordinate.y = D_00541CE0.areas[side].top;
        coordinate.z = 1.0f;
        coordinate.w = 1.0f;
        emit_transformed_render_vertex(&position, color, &coordinate);
    }
    flush_render_packet_batch();
}
