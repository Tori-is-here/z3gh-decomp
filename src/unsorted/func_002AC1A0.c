#include "m2c_prelude.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Work {
    s32 unknown_00;
    u8 *textures;
    s32 unknown_08;
    u8 phase;
} Work;

extern Work *D_004284A4;
extern void set_resource_translation_context(u8 *, u32);
extern void func_00137930(s32, Vector *, s32, u64, u64);
extern void emit_transformed_render_vertex(Vector *, Vector *, Vector *);
extern void flush_render_packet_batch(void);

void func_002AC1A0(void)
{
    Work *work = D_004284A4;
    Vector start;
    Vector end;
    Vector start_uv;
    Vector end_uv;
    Vector color;

    if (work != 0 && work->textures != 0) {
        set_resource_translation_context(work->textures, 0x820000);
        color.x = 1.0f;
        color.y = 1.0f;
        color.z = 1.0f;
        color.w = 1.0f;
        start.x = 0.0f;
        start.y = 0.0f;
        start.z = 0.0f;
        end.x = 640.0f;
        end.y = 448.0f;
        end.z = start.z;
        start_uv.x = 0.0f;
        start_uv.y = 0.0f;
        start_uv.z = 1.0f;
        end_uv.x = 600.0f;
        end_uv.y = 450.0f;
        end_uv.z = 1.0f;
        func_00137930(0x40000C26, &color, 0, 0x44, 0x70800000000 | 0x96000A);
        emit_transformed_render_vertex(&start, &color, &start_uv);
        emit_transformed_render_vertex(&end, &color, &end_uv);
        flush_render_packet_batch();
        work->phase = 3;
    }
}
