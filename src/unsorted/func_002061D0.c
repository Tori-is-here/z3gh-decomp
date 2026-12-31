#include "m2c_prelude.h"
#include "vector4.h"
#include "vu_inline.h"
typedef struct Particle Particle;

struct Particle {
    Particle *next;
    Particle *previous;
    f32 age;
    u32 flags;
    Vector4 position;
    u8 unknown_20[0x10];
    Vector4 rotation;
    u8 unknown_40[0x10];
    Vector4 color;
    f32 left, top, right, bottom;
    f32 size;
    f32 scale;
};

typedef struct Descriptor {
    u8 unknown_00[8];
    u32 flags;
    u8 unknown_0C[0x94];
    s32 blend;
    s32 texture;
} Descriptor;

typedef struct Record {
    u8 unknown_00[0x14];
    Descriptor *descriptor;
    u8 unknown_18[0x24];
    Particle *first;
    u8 unknown_40[4];
    Particle *end;
} Record;

extern u32 D_00427918;
extern Vector4 *D_0042823C;
extern u64 D_00404620[];
extern void queue_zbuf_register_update(s32, s32);
extern s32 update_render_state_token_pair(s32, u32);
extern void set_render_dispatch_mode(s32);
extern void push_vu_register_state(const void *);
extern void copy_vu_matrix_stack_top_or_load(const void *);
extern s32 discard_vu_matrix_states(s32);
extern void write_motion_matrix_from_quaternion(void *, const Vector4 *, const Vector4 *);
extern void flush_render_packet_batch(void);
extern void emit_render_packet_state(s32);
extern void func_00135140(s32, u32, void *, s32, u64, s32);
extern void func_001367F0(Vector4 *, Vector4 *, Vector4 *);
extern void func_001368D0(Vector4 *, Vector4 *, Vector4 *, Vector4 *);

/* Draws a list of particles as squares that keep their own rotation. */
/* Draws all particles of an emitter as squares in space, with or without a texture. */
void func_002061D0(Record *record)
{
    Descriptor *descriptor = record->descriptor;
    Particle *particle = record->first;
    Particle *end = (Particle *)&record->end;
    s32 count = 0;
    s32 is_first = 1;
    u32 mode = 2;
    u64 blend = 0;
    u32 token = D_00427918;
    Vector4 corners[4];
    s32 texture;
    f32 size;
    if (descriptor->flags & 1) {
        mode |= 0x800;
        blend = D_00404620[descriptor->blend];
    }
    if (descriptor->flags & 2)
        mode |= 0x1000;
    queue_zbuf_register_update(0, (descriptor->flags & 0x2000000) != 0);
    if (!(descriptor->flags & 0x1000000))
        update_render_state_token_pair(0, (D_00427918 & 0xFFF9FFFF) | 0x20000);
    set_render_dispatch_mode(1);
    push_vu_register_state(NULL);
    if (descriptor->flags & 0x1000) {
        texture = descriptor->texture;
        mode |= 0x24;
        for (; particle != end; particle = particle->next) {
            Vector4 coordinates[4];
            Vector4 tinted;
            Vector4 *color;
            if (particle->flags & 1)
                continue;
            if (D_0042823C) {
                vu_multiply(&tinted, &particle->color, D_0042823C);
                color = &tinted;
            } else {
                color = &particle->color;
            }
            size = particle->size * particle->scale;
            coordinates[0].v[0] = particle->left;
            coordinates[0].v[1] = particle->top;
            coordinates[0].v[2] = 1.0f;
            coordinates[0].v[3] = 1.0f;
            coordinates[1].v[0] = particle->right;
            coordinates[1].v[1] = particle->top;
            coordinates[1].v[2] = 1.0f;
            coordinates[1].v[3] = 1.0f;
            coordinates[2].v[0] = particle->left;
            coordinates[2].v[1] = particle->bottom;
            coordinates[2].v[2] = 1.0f;
            coordinates[2].v[3] = 1.0f;
            coordinates[3].v[0] = particle->right;
            coordinates[3].v[1] = particle->bottom;
            coordinates[3].v[2] = 1.0f;
            coordinates[3].v[3] = 1.0f;
            write_motion_matrix_from_quaternion(NULL, &particle->rotation, &particle->position);
            corners[0].v[0] = -size;
            corners[0].v[1] = size;
            corners[0].v[2] = 0.0f;
            corners[0].v[3] = 1.0f;
            corners[1].v[0] = size;
            corners[1].v[1] = size;
            corners[1].v[2] = 0.0f;
            corners[1].v[3] = 1.0f;
            corners[2].v[0] = -size;
            corners[2].v[1] = -size;
            corners[2].v[2] = 0.0f;
            corners[2].v[3] = 1.0f;
            corners[3].v[0] = size;
            corners[3].v[1] = -size;
            corners[3].v[2] = 0.0f;
            corners[3].v[3] = 1.0f;
            vu_transform_point(&corners[0], &corners[0]);
            vu_transform_point(&corners[1], &corners[1]);
            vu_transform_point(&corners[2], &corners[2]);
            vu_transform_point(&corners[3], &corners[3]);
            copy_vu_matrix_stack_top_or_load(NULL);
            if (count == 128) {
                is_first = 1;
                count = 0;
                flush_render_packet_batch();
                set_render_dispatch_mode(is_first);
            }
            if (is_first) {
                func_00135140(1, mode, NULL, texture, blend, 0);
                texture = -1;
                is_first = 0;
            } else {
                emit_render_packet_state(-1);
            }
            func_001367F0(&corners[0], color, &coordinates[0]);
            func_001367F0(&corners[1], color, &coordinates[1]);
            func_001367F0(&corners[2], color, &coordinates[2]);
            func_001367F0(&corners[3], color, &coordinates[3]);
            count++;
        }
    } else {
        for (; particle != end; particle = particle->next) {
            Vector4 tinted;
            Vector4 *color;
            if (particle->flags & 1)
                continue;
            if (D_0042823C) {
                vu_multiply(&tinted, &particle->color, D_0042823C);
                color = &tinted;
            } else {
                color = &particle->color;
            }
            size = particle->size * particle->scale;
            write_motion_matrix_from_quaternion(NULL, &particle->rotation, &particle->position);
            corners[0].v[0] = -size;
            corners[0].v[1] = -size;
            corners[0].v[2] = 0.0f;
            corners[0].v[3] = 1.0f;
            corners[1].v[0] = size;
            corners[1].v[1] = -size;
            corners[1].v[2] = 0.0f;
            corners[1].v[3] = 1.0f;
            corners[2].v[0] = -size;
            corners[2].v[1] = size;
            corners[2].v[2] = 0.0f;
            corners[2].v[3] = 1.0f;
            corners[3].v[0] = size;
            corners[3].v[1] = size;
            corners[3].v[2] = 0.0f;
            corners[3].v[3] = 1.0f;
            vu_transform_point(&corners[0], &corners[0]);
            vu_transform_point(&corners[1], &corners[1]);
            vu_transform_point(&corners[2], &corners[2]);
            vu_transform_point(&corners[3], &corners[3]);
            copy_vu_matrix_stack_top_or_load(NULL);
            if (count == 128) {
                is_first = 1;
                count = 0;
                flush_render_packet_batch();
                set_render_dispatch_mode(is_first);
            }
            if (is_first) {
                func_00135140(1, mode, NULL, -1, blend, 0);
                is_first = 0;
            } else {
                emit_render_packet_state(-1);
            }
            func_001368D0(&corners[0], color, &corners[1], color);
            func_001368D0(&corners[2], color, &corners[3], color);
            count++;
        }
    }
    discard_vu_matrix_states(1);
    flush_render_packet_batch();
    set_render_dispatch_mode(0);
    update_render_state_token_pair(0, token);
}
