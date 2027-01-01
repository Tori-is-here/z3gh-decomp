#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vector;

typedef union Color {
    f32 v[4];

    struct {
        f32 x, y, z, w;
    } position;

    struct {
        f32 r, g, b, a;
    } color;
} __attribute__((aligned(16))) Color;

typedef struct Actor {
    u8 unknown_0000[0x1350];
    s32 side;
} Actor;

typedef struct Node {
    Vector position;
    u8 unknown_10[0x10];
    Vector direction;
    u8 unknown_30[8];
    struct Node *next;
    u8 unknown_3C[4];
} Node;

typedef struct Chain {
    Node nodes[60];
    Node end;
    Node start;
} Chain;

typedef struct Shape {
    u8 unknown_00[0x10];
    u128 color;
    u8 unknown_20[0x18];
    f32 head_size;
    f32 head_distance;
    u8 unknown_40[4];
    f32 width;
    u8 unknown_48[8];
    f32 alpha;
    u8 unknown_54[0x2C];
    s16 has_head;
    u8 unknown_82[6];
    s16 bank;
    s16 index;
    u8 unknown_8C[0x18];
    f32 is_fading;
} Shape;

typedef struct Trail {
    Shape *shape;
    s32 unknown_04;
    Vector *eye;
    u8 unknown_0C[8];
    Actor *actor;
    u8 unknown_18[8];
    f32 time;
    s32 unknown_24;
    f32 duration;
    f32 fade;
    u64 blend;
    u8 unknown_38[6];
    s16 chain;
    s32 length;
    s32 left;
    s32 head_texture;
    s32 body_texture;
    u64 head_blend;
    f32 distance;
} Trail;

extern Chain *g_shared_state_mask_context;
extern u8 *func_0020D630(s32, s32, s32);
extern s32 func_0020D360(s32, s32, s32);
extern void set_resource_translation_context(u8 *, s32);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, void *, void *);
extern f32 normalize_vector3_in_place(void *);
extern void queue_zbuf_register_update(u32, u32);
extern void func_00135CA0(s32, s32, s32, void *, s32, u64, s32);
extern void func_00136CE0(void *, void *);
extern void func_00135140(s32, s32, void *, s32, u64, s32);
extern void func_001367F0(void *, void *, void *);
extern void func_002D0EE0(Node *, Trail *, void *);
extern void flush_render_packet_batch(void);
#pragma opt_lifetimes off

/* Draws the head of a light trail and the ribbon of segments behind it. */
void func_002D1140(Trail *trail)
{
    Chain *chain = &g_shared_state_mask_context[trail->chain];
    Shape *shape = trail->shape;
    Node *end = &chain->end;
    s32 side = trail->actor->side;
    Node *node = chain->start.next;
    s32 i = 0;
    if (node->next == end)
        return;
    {
        Color rect = {{0.0f, 0.0f, 1.0f, 1.0f}};
        Color color;
        Vector corners[4];
        Vector points[4];
        Vector position;
        Vector view;
        Vector normal;
        Vector offset;
        Vector size;
        f32 part;
        f32 fade;
        *(u128 *)&color = shape->color;
        if (trail->time <= 0.0f)
            return;
        part = 1.0f;
        fade = 1.0f;
        if (trail->time < trail->duration) {
            part = trail->time / trail->duration;
            fade = part * part;
        }
        trail->fade = fade;
        color.v[3] = shape->alpha;
        set_resource_translation_context(func_0020D630(side, shape->bank, shape->index),
                                         func_0020D360(side, shape->bank, shape->index));
        queue_zbuf_register_update(0, 1);
        if (shape->has_head) {
            func_00135CA0(1, 0xC21, 0, &rect, trail->head_texture, trail->head_blend, 0);
            vu_subtract(&offset, trail->eye, &node->position);
            scale_normalize_xyz_copy_and_return_length(shape->head_distance, &offset, &offset);
            vu_add(&position, &node->position, &offset);
            size.x = shape->head_size * part;
            size.y = shape->head_size * part;
            size.z = 0.0f;
            size.w = 1.0f;
            func_00136CE0(&position, &size);
            flush_render_packet_batch();
        }
        if (trail->length < 3) {
            queue_zbuf_register_update(0, 0);
            return;
        }
        func_00135140(1, 0x836, &color, trail->body_texture, trail->blend, 0);
        vu_subtract(&view, &node->position, trail->eye);
        vu_cross(&normal, &node->direction, &view);
        normalize_vector3_in_place(&normal);
        {
            f32 transparent = 0.0f;
            if (shape->is_fading != transparent)
                color.v[3] = transparent;
        }
        points[0].x = 0.0f;
        points[0].y = 0.0f;
        points[0].z = 1.0f;
        points[0].w = 1.0f;
        points[1].x = 0.0f;
        points[1].y = 1.0f;
        points[1].z = 1.0f;
        points[1].w = 1.0f;
        points[2].x = 1.0f;
        points[2].y = 0.0f;
        points[2].z = 1.0f;
        points[2].w = 1.0f;
        points[3].x = 1.0f;
        points[3].y = 1.0f;
        points[3].z = 1.0f;
        points[3].w = 1.0f;
        scale_normalize_xyz_copy_and_return_length(shape->width * fade, &offset, &normal);
        vu_add(&corners[0], &node->position, &offset);
        vu_subtract(&corners[1], &node->position, &offset);
        vu_add(&corners[2], &node->next->position, &offset);
        vu_subtract(&corners[3], &node->next->position, &offset);
        func_001367F0(&corners[0], &color, &points[0]);
        func_001367F0(&corners[1], &color, &points[1]);
        func_001367F0(&corners[2], &color, &points[2]);
        func_001367F0(&corners[3], &color, &points[3]);
        node = node->next;
        trail->distance = 0.0f;
        for (; node != end; node = node->next, i++) {
            trail->left = trail->length - (i + 2);
            func_002D0EE0(node, trail, &color);
        }
        flush_render_packet_batch();
        queue_zbuf_register_update(0, 0);
    }
}
