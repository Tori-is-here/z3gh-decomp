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
    Vector4 color;
    f32 left, top, right, bottom;
    f32 size;
    f32 scale;
    f32 angle;
};

typedef struct Descriptor {
    u8 unknown_00[8];
    u32 flags;
    u8 unknown_0C[0x58];
    f32 stretch;
    u8 unknown_68[0x38];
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
extern void flush_render_packet_batch(void);
extern void emit_render_packet_state(s32);
extern void func_00135140(s32, u32, void *, s32, u64, s32);
extern void func_001367F0(Vector4 *, Vector4 *, Vector4 *);
extern void func_001368D0(Vector4 *, Vector4 *, Vector4 *, Vector4 *);
extern void lookup_phase_sine_cosine(s16, f32 *, f32 *);
extern Vector4 D_004D3480[], D_004D3490[];

static inline void vu_set_corners(Vector4 *corners, Vector4 *position, Vector4 *right, Vector4 *up, float x,
                                  float y, float z, float w)
{
    unsigned int a;
    unsigned int b;
    unsigned int c;
    unsigned int d;
    asm volatile {
        lqc2 vf6, 0(right)
        lqc2 vf7, 0(right)
        lqc2 vf1, 0(up)
        mfc1 a, x
        mfc1 b, y
        mfc1 c, z
        mfc1 d, w
        qmtc2 a, vf2
        qmtc2 b, vf3
        qmtc2 c, vf4
        qmtc2 d, vf5
        vmulax.xyz ACC, vf6, vf2x
        vmaddx.xyz vf6, vf1, vf3x
        vmulax.xyz ACC, vf7, vf4x
        vmaddx.xyz vf7, vf1, vf5x
        lqc2 vf1, 0(position)
        vmove.xyzw vf2, vf1
        vmove.xyzw vf3, vf1
        vmove.xyzw vf4, vf1
        vadd.xyz vf8, vf6, vf7
        vsub.xyz vf1, vf1, vf6
        vadd.xyz vf4, vf4, vf6
        vadd.xyz vf2, vf2, vf8
        vsub.xyz vf3, vf3, vf8
        vadd.xyz vf1, vf1, vf7
        vsub.xyz vf4, vf4, vf7
        sqc2 vf2, 0x10(corners)
        sqc2 vf3, 0x20(corners)
        sqc2 vf1, 0(corners)
        sqc2 vf4, 0x30(corners)
    }
}

/* Draws particles as flat squares that face the camera, stretched along their movement and turned by their
 * angle. */
void func_00207CB0(Record *record)
{
    Descriptor *descriptor = record->descriptor;
    Particle *particle = record->first;
    Particle *end = (Particle *)&record->end;
    s32 count = 0;
    s32 is_first = 1;
    u32 mode = 2;
    u64 blend = 0;
    u32 token = D_00427918;
    Vector4 *right = D_004D3490;
    Vector4 *up = D_004D3480;
    Vector4 corners[4];
    s32 texture;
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
    if (descriptor->flags & 0x1000) {
        texture = descriptor->texture;
        mode |= 0x24;
        for (; particle != end; particle = particle->next) {
            Vector4 coordinates[4];
            Vector4 tinted;
            f32 size;
            f32 stretch;
            f32 cosine[2];
            f32 sine[2];
            Vector4 *position;
            Vector4 *color;
            if (particle->flags & 1)
                continue;
            position = &particle->position;
            if (D_0042823C) {
                vu_multiply(&tinted, &particle->color, D_0042823C);
                color = &tinted;
            } else {
                color = &particle->color;
            }
            size = particle->size * particle->scale;
            stretch = 1.0f + descriptor->stretch;
            lookup_phase_sine_cosine(32768.0f * particle->angle / 180.0f, &sine[0], &cosine[0]);
            sine[0] *= size;
            cosine[0] *= size;
            sine[1] = -sine[0] * stretch;
            cosine[1] = cosine[0] * stretch;
            vu_set_corners(corners, position, right, up, cosine[0], sine[0], sine[1], cosine[1]);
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
            f32 size;
            f32 stretch;
            f32 cosine[2];
            f32 sine[2];
            Vector4 *position;
            Vector4 *color;
            if (particle->flags & 1)
                continue;
            position = &particle->position;
            if (D_0042823C) {
                vu_multiply(&tinted, &particle->color, D_0042823C);
                color = &tinted;
            } else {
                color = &particle->color;
            }
            size = particle->size * particle->scale;
            stretch = 1.0f + descriptor->stretch;
            lookup_phase_sine_cosine(32768.0f * particle->angle / 180.0f, &sine[0], &cosine[0]);
            sine[0] *= size;
            cosine[0] *= size;
            sine[1] = -sine[0] * stretch;
            cosine[1] = cosine[0] * stretch;
            vu_set_corners(corners, position, right, up, cosine[0], sine[0], sine[1], cosine[1]);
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
    flush_render_packet_batch();
    set_render_dispatch_mode(0);
    update_render_state_token_pair(0, token);
}
