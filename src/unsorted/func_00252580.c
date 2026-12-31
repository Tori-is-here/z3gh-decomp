#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Actor {
    u8 unknown_0000[0x1350];
    s32 side;
} Actor;

typedef struct Shape {
    u8 unknown_00[0x20];
    s16 bank, index;
    u8 unknown_24[8];
    s32 joint;
    u8 unknown_30[0xC];
    f32 offset, head_distance, head_size;
    s16 head_texture, body_texture;
    f32 width;
    u8 unknown_50[4];
    f32 length;
    u8 unknown_58[0x88];
    s16 kind;
} Shape;

typedef struct Beam {
    f32 time;
    s16 flags;
    u8 unknown_06[2];
    Actor *actor;
    Shape *shape;
    Vector start, end, direction;
    Vector spread;
    u8 unknown_50[4];
    f32 scroll;
    u8 *start_effect, *end_effect;
} Beam;

typedef struct Projectiles {
    u8 unknown_00[0x7C];
    u8 *effect;
    s16 flags;
    s16 side;
} Projectiles;

extern u8 *g_render_data_base;
extern Projectiles *D_00427A64;
extern u8 *func_0020D630(s32, s32, s32);
extern s32 func_0020D360(s32, s32, s32);
extern void set_resource_translation_context(u8 *, s32);
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, void *, void *);
extern f32 distance_between_xyz_points(void *, void *);
extern void func_0020C410(void *);
extern void func_0020C300(void);
extern void copy_vu_matrix_stack_top_or_load(void *);
extern void dispatch_descriptor_record_phase_callbacks(u8 *);
extern void queue_zbuf_register_update(u32, u32);
extern void func_00135CA0(s32, s32, s32, void *, s32, s32, s32);
extern void func_00136CE0(void *, void *);
extern void func_00135140(s32, s32, s32, s32, s32, s32);
extern void func_001369C0(void *, void *);
extern void flush_render_packet_batch(void);

static inline void add_vectors(void *a, void *b, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

static inline void subtract_vectors(void *a, void *b, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

static inline void use_shape(s32 side, Shape *shape)
{
    u8 *textures = func_0020D630(side, shape->bank, shape->index);
    set_resource_translation_context(textures, func_0020D360(side, shape->bank, shape->index));
}

static inline void draw_effect(u8 **effect, void *position)
{
    copy_vu_matrix_stack_top_or_load(0);
    vu_translate(position);
    dispatch_descriptor_record_phase_callbacks(*effect);
}

static inline void vu_add_reversed(void *dst, void *b, void *a)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

static inline void vu_subtract_reversed(void *dst, void *b, void *a)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

static inline void add_vectors_reversed(void *b, void *a, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

static inline void subtract_into(void *a, void *dst, void *b)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

void func_00252580(Beam *beam)
{
    Vector view, eye, start, end, offset, size, rect, corners[4], points[4], toward, normal, side;
    Shape *shape = beam->shape;
    Actor *actor = beam->actor;
    s32 side_index, i;
    f32 fade, length, width, scroll, unit, span, faded;

    side_index = actor->side;
    use_shape(side_index, shape);
    fade = 1.0f;
    if (beam->time < 12.0f) {
        f32 part = beam->time / 12.0f;
        fade = part * part;
    }
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            vu_add(&start, &beam->start, &beam->spread);
            vu_add(&end, &beam->end, &beam->spread);
        } else {
            vu_subtract(&start, &beam->start, &beam->spread);
            vu_subtract(&end, &beam->end, &beam->spread);
        }
        push_vu_register_state(0);
        vu_load_transform(g_render_data_base + 0x60);
        scale_normalize_xyz_copy_and_return_length(shape->offset, &offset, &beam->direction);
        vu_add_reversed(&offset, &start, &offset);
        vu_subtract(&view, *(void **)(g_render_data_base + 0x264), &offset);
        func_0020C410(&view);
        if (beam->start_effect)
            draw_effect(&beam->start_effect, &offset);
        if (beam->end_effect && !(beam->flags & 0x2000))
            draw_effect(&beam->end_effect, &end);
        pop_vu_register_states(1);
        func_0020C300();
        queue_zbuf_register_update(0, 1);
        if (beam->time > 0.0f) {
            vu_subtract_reversed(&eye, &start, *(void **)(g_render_data_base + 0x264));
            scale_normalize_xyz_copy_and_return_length(shape->head_distance, &eye, &eye);
            add_vectors_reversed(&eye, &start, &view);
            size.x = shape->head_size * fade;
            size.y = shape->head_size * fade;
            size.z = 0.0f;
            size.w = 1.0f;
            rect.x = 0.0f;
            rect.y = 0.0f;
            rect.z = 1.0f;
            rect.w = 1.0f;
            func_00135CA0(1, 0xC21, 0, &rect, shape->head_texture, 0x48, 0);
            func_00136CE0(&view, &size);
            flush_render_packet_batch();
        }
        if (beam->time > 0.0f) {
            length = distance_between_xyz_points(&start, &end);
            width = shape->width;
            unit = shape->length;
            scroll = beam->scroll;
            faded = width * fade;
            span = 2.0f * width;
            span *= unit;
            length /= span;
            length += scroll;
            points[0].x = scroll;
            points[0].y = 0.0f;
            points[0].z = 1.0f;
            points[0].w = 1.0f;
            points[1].x = scroll;
            points[1].y = 1.0f;
            points[1].z = 1.0f;
            points[1].w = 1.0f;
            points[2].x = length;
            points[2].y = 0.0f;
            points[2].z = 1.0f;
            points[2].w = 1.0f;
            points[3].x = length;
            points[3].y = 1.0f;
            points[3].z = 1.0f;
            points[3].w = 1.0f;
            subtract_into(&start, &toward, *(void **)(g_render_data_base + 0x264));
            vu_cross(&normal, &beam->direction, &toward);
            scale_normalize_xyz_copy_and_return_length(faded, &side, &normal);
            add_vectors_reversed(&side, &start, &corners[0]);
            subtract_vectors(&start, &side, &corners[1]);
            add_vectors(&end, &side, &corners[2]);
            subtract_vectors(&end, &side, &corners[3]);
            func_00135140(1, 0xC24, 0, shape->body_texture, 0x48, 0);
            func_001369C0(&corners[0], &points[0]);
            func_001369C0(&corners[1], &points[1]);
            func_001369C0(&corners[2], &points[2]);
            func_001369C0(&corners[3], &points[3]);
            flush_render_packet_batch();
        }
        queue_zbuf_register_update(0, 0);
    }
    if (D_00427A64->effect && D_00427A64->side == actor->side) {
        u8 *textures = func_0020D630(0, 7, 0);

        set_resource_translation_context(textures, func_0020D360(side_index, 7, 0));
        push_vu_register_state(0);
        vu_load_transform(g_render_data_base + 0x60);
        vu_subtract(&view, *(void **)(g_render_data_base + 0x264), &beam->end);
        func_0020C410(&view);
        copy_vu_matrix_stack_top_or_load(0);
        vu_translate(&beam->end);
        dispatch_descriptor_record_phase_callbacks(D_00427A64->effect);
        pop_vu_register_states(1);
        func_0020C300();
    }
}
