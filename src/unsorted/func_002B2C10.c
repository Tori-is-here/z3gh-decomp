#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Vector4 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vector4;

typedef struct Line {
    s32 is_textured;
    u8 *textures;
    s32 image;
    s32 texture_flags;
    u32 mode;
    u32 flags;
    u8 unknown_18[0x18];
    Vector first_place;
    Vector second_place;
    u8 unknown_50[0x10];
    Vector first;
    Vector second;
    u8 unknown_80[0x10];
    Vector4 color;
    u8 unknown_A0[0x20];
    u64 first_register;
    u64 second_register;
} Line;

typedef struct Object {
    s32 index;
} Object;

typedef struct Task {
    Object *object;
    u8 unknown_04[0x24];
    s8 layer;
} Task;

extern Line D_005710B0[][2];
extern void emit_transformed_render_vertex(Vector *, Vector4 *, Vector *);
extern void flush_render_packet_batch(void);
extern void func_00137930(u32, s32, s32, u64, u64);
extern void func_001383D0(Vector *, Vector4 *, Vector *, Vector4 *);
extern void queue_zbuf_register_update(s32, s32);
extern void set_resource_translation_context(u8 *, s32);

/* Draws a line, with two fainter lines above and below it when it glows. */
s32 func_002B2C10(Task *task)
{
    Line *line = &D_005710B0[task->object->index][task->layer];
    Vector4 color;
    Vector first;
    Vector second;

    if (line->textures != 0)
        set_resource_translation_context(line->textures, line->texture_flags);
    queue_zbuf_register_update(2, (line->flags & 0x40) != 0);
    line->mode |= 0x402;
    if (line->is_textured != 0 && line->image != -1) {
        color = line->color;
        func_00137930(line->mode, 0, line->image, line->first_register, line->second_register);
        emit_transformed_render_vertex(&line->first, &color, &line->first_place);
        emit_transformed_render_vertex(&line->second, &color, &line->second_place);
        if (line->flags & 0x80) {
            color.w *= 0.25f;
            first.x = line->first.x;
            first.y = line->first.y;
            first.z = line->first.z;
            first.w = line->first.w;
            second.x = line->second.x;
            second.y = line->second.y;
            second.z = line->second.z;
            second.w = line->second.w;
            first.y -= 1.0f;
            second.y -= 1.0f;
            emit_transformed_render_vertex(&first, &color, &line->first_place);
            emit_transformed_render_vertex(&second, &color, &line->second_place);
            first.y += 2.0f;
            second.y += 2.0f;
            emit_transformed_render_vertex(&first, &color, &line->first_place);
            emit_transformed_render_vertex(&second, &color, &line->second_place);
        }
    } else {
        color = line->color;
        func_00137930(line->mode & ~0x24, 0, -1, line->first_register, 0);
        func_001383D0(&line->first, &color, &line->second, &color);
        if (line->flags & 0x80) {
            color.w *= 0.25f;
            first.x = line->first.x;
            first.y = line->first.y;
            first.z = line->first.z;
            first.w = line->first.w;
            second.x = line->second.x;
            second.y = line->second.y;
            second.z = line->second.z;
            second.w = line->second.w;
            first.y -= 1.0f;
            second.y -= 1.0f;
            func_001383D0(&first, &color, &second, &color);
            first.y += 2.0f;
            second.y += 2.0f;
            func_001383D0(&first, &color, &second, &color);
        }
    }
    flush_render_packet_batch();
    queue_zbuf_register_update(2, 0);
    return 1;
}
