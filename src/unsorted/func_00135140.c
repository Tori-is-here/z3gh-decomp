#include "m2c_prelude.h"

typedef struct Vector {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vector;

typedef struct State {
    Vector rows[30];
} State;

typedef union TextureSampling {
    u128 both;

    struct {
        u64 value, register_id;
    } part;
} TextureSampling;

typedef struct DrawPacket {
    u32 dma_tag, unknown_04, unknown_08, unknown_0C;
    u64 unpack;
    u32 first_loops, first_bits;
    s32 first_offset;
    f32 first_scale;
    u32 second_loops, second_bits;
    s32 second_offset;
    f32 second_scale;
    u32 third_loops, third_bits;
    s32 third_offset;
    f32 third_scale;
    f32 color[4];

    union {
        struct {
            f32 distance, red, green, blue;
        } fog;

        s32 value;
    } effect;

    s32 filter;
    f32 filter_alpha;
    u8 unknown_70[8];
    f32 ambient[4];
    u8 unknown_88[0x40];
    s32 unknown_C8;
    u32 direct;
    u64 gif_tag, gif_registers;
    u64 clamp, clamp_register;
    s32 test, unknown_F4;
    u64 test_register;
    u64 blend, blend_register;
    u64 texture, texture_register;
    s32 fog_color, unknown_124;
    u64 fog_color_register;
    TextureSampling sampling;
} DrawPacket;

typedef struct ImageObject {
    u8 unknown_000[0x220];
    TextureSampling sampling;
} ImageObject;

typedef struct Resource {
    u8 unknown_00[8];
    ImageObject *object;
    u8 unknown_0C[8];
    u32 upload, link;
    s32 flags;
    u8 unknown_20[8];
    u32 palette_upload;
} Resource;

typedef struct Tag {
    u32 kind, address, unknown_08, unknown_0C;
} Tag;

typedef struct VertexPacket {
    u32 dma_tag, unknown_04, unknown_08, unknown_0C;
    u32 unknown_10, unknown_14;
    u64 unpack;
    s32 is_strip, unknown_24, unknown_28, unknown_2C;
    u32 start, unknown_34, unknown_38, unknown_3C;
} VertexPacket;

extern s32 g_mode_render_state_word_a_00427920, g_mode_render_state_word_b_00427ED0;
extern s32 D_00427918, D_00427ED4, D_00427EDC, D_00427EE0, D_00427EE4;
extern f32 D_00427928, D_0042792C, D_00427930, D_00427ED8;
extern u8 *D_00427EA8, *D_00427EF8, *D_00427EFC, *D_00427F00, *D_00427F04, *D_00427F0C;
extern s32 D_00427EF0, D_00427EF4, D_00427F08, D_00427F10, D_00427F14, D_00427F18, D_00427F1C;
extern f32 D_003A6BE0[4];
extern State D_00412480;
extern Vector D_00412490[4];
extern u32 g_mode_render_context_reset_word_00427EB8;
extern u64 D_003A6BC0[2];
extern void (*D_00434724[])(DrawPacket *, Resource *, s32);
extern s32 get_or_update_render_resource_state(u32, s32, s32, s32, Resource **, s32);
extern Vector D_00412610[4];
extern void push_vu_register_state(const void *);
extern void pop_vu_register_states(u32);
extern void invert_affine_matrix_or_current_vu_transform(const void *);
extern f32 normalize_vector3_in_place(Vector *);
extern void flush_render_packet_batch(void);
extern s32 append_cached_render_state_packet(u8 **, s32, u32);

static inline void copy_state(State *target, State *source)
{
    asm volatile {
        addiu v1, zero, 7
        lqc2 vf1, 0(source)
        lqc2 vf2, 16(source)
    loop:
        addiu v1, v1, -1
        lqc2 vf3, 32(source)
        lqc2 vf4, 48(source)
        sqc2 vf1, 0(target)
        sqc2 vf2, 16(target)
        sqc2 vf3, 32(target)
        sqc2 vf4, 48(target)
        lqc2 vf1, 64(source)
        lqc2 vf2, 80(source)
        addiu source, source, 64
        addiu target, target, 64
        bnez v1, loop
        nop
        sqc2 vf1, 0(target)
        sqc2 vf2, 16(target)
    }
}

static inline void store_matrix(Vector *target)
{
    asm volatile {
        sqc2 vf28, 0(target)
        sqc2 vf29, 0x10(target)
        sqc2 vf30, 0x20(target)
        sqc2 vf31, 0x30(target)
    }
}

static inline void load_matrix(Vector *source)
{
    asm volatile {
        lqc2 vf28, 0(source)
        lqc2 vf29, 0x10(source)
        lqc2 vf30, 0x20(source)
        lqc2 vf31, 0x30(source)
    }
}

static inline void store_translation(Vector *target)
{
    asm volatile {
        sqc2 vf31, 0(target)
    }
}

static inline void load_translation(Vector *source)
{
    asm volatile {
        lqc2 vf31, 0(source)
    }
}

static inline void negate_vector(Vector *vector)
{
    asm volatile {
        lqc2 vf1, 0(vector)
        vsub.xyz vf1, vf0, vf1
        sqc2 vf1, 0(vector)
    }
}

void func_00135140(s32 is_strip, s32 flags, f32 *color, s32 image, s64 blend, s64 texture)
{
    u8 *packet;
    Resource *resource;
    Vector direction, position;
    Vector matrix[4];
    DrawPacket *draw;
    s32 allowed, forced, bits, loops, loaded;
    f32 level, alpha;
    f32 *target;
    s32 is_second;
    void (*callback)(DrawPacket *, Resource *, s32);

    is_second = 0;
    flush_render_packet_batch();
    packet = D_00427EA8;
    if (D_00427ED4 != 0) {
        allowed = g_mode_render_state_word_a_00427920 | 0x80;
        forced = ~g_mode_render_state_word_a_00427920 & g_mode_render_state_word_b_00427ED0;
    } else {
        allowed = g_mode_render_state_word_a_00427920 & ~0x80;
        forced = ~allowed & g_mode_render_state_word_b_00427ED0 & ~0x80;
    }
    flags = forced | (flags & allowed);
    if (color == NULL) {
        switch (flags & 0x700) {
        case 0x300:
            flags &= ~0x700;
            flags |= 0x200;
            break;
        case 0x200:
        case 0x400:
            break;
        default:
            flags &= ~0x700;
            flags |= 0x400;
            break;
        }
    }
    if ((flags & 0x2000) || (flags & 9) != 9)
        flags &= ~0x4000;
    D_00427EF4 = flags;
    D_00427EF8 = packet;
    append_cached_render_state_packet(&packet, 7, flags);
    if (flags & 0x300000) {
        push_vu_register_state(NULL);
        store_translation(&position);
        load_matrix(D_00412610);
        if (flags & 0x200000) {
            {
                Vector *target = &direction;
                Vector *source = &position;

                asm volatile {
                    lqc2 vf1, 0(source)
                    vmulax.xyzw ACC, vf28, vf1x
                    vmadday.xyzw ACC, vf29, vf1y
                    vmaddaz.xyzw ACC, vf30, vf1z
                    vmaddw.xyzw vf1, vf31, vf0w
                    sqc2 vf1, 0(target)
                }
            }
            negate_vector(&direction);
        } else {
            direction.x = 0.0f;
            direction.y = 0.0f;
            direction.z = 1.0f;
            direction.w = 1.0f;
        }
        invert_affine_matrix_or_current_vu_transform(NULL);
        {
            Vector *target = &direction;
            Vector *source = &direction;

            asm volatile {
                lqc2 vf1, 0(source)
                vmulax.xyzw ACC, vf28, vf1x
                vmadday.xyzw ACC, vf29, vf1y
                vmaddz.xyz vf1, vf30, vf1z
                sqc2 vf1, 0(target)
            }
        }
        direction.y = 0.0f;
        if (normalize_vector3_in_place(&direction) != 0.0f) {
            matrix[0].x = direction.z;
            matrix[0].y = 0.0f;
            matrix[0].z = -direction.x;
            matrix[0].w = 0.0f;
            matrix[1].x = 0.0f;
            matrix[1].y = 1.0f;
            matrix[1].z = 0.0f;
            matrix[1].w = 0.0f;
            matrix[2].x = direction.x;
            matrix[2].y = 0.0f;
            matrix[2].z = direction.z;
            matrix[2].w = 0.0f;
            load_matrix(matrix);
            load_translation(&position);
            store_matrix(D_00412490);
            pop_vu_register_states(1);
        } else {
            pop_vu_register_states(1);
            store_matrix(D_00412490);
        }
    } else {
        store_matrix(D_00412490);
    }
    D_00427F04 = packet;
    ((Tag *)packet)->kind = 0x1000001E;
    ((Tag *)packet)->address = (u32)packet;
    ((Tag *)packet)->unknown_08 = 0;
    ((Tag *)packet)->unknown_0C = 0;
    packet += sizeof(Tag);
    copy_state((State *)packet, &D_00412480);
    packet += sizeof(State);
    loaded = 0;
    resource = NULL;
    if (image >= 0)
        loaded = get_or_update_render_resource_state(g_mode_render_context_reset_word_00427EB8, image, 0, 1,
                                                     &resource, 0);
    if (resource != NULL) {
        if (loaded & 2) {
            ((Tag *)packet)->kind = 0x50000000;
            ((Tag *)packet)->address = resource->palette_upload;
            ((Tag *)packet)->unknown_08 = 0;
            ((Tag *)packet)->unknown_0C = 0;
            packet += sizeof(Tag);
        }
        if (loaded & 1) {
            ((Tag *)packet)->kind = 0x50000000;
            ((Tag *)packet)->address = resource->upload;
            ((Tag *)packet)->unknown_08 = 0;
            ((Tag *)packet)->unknown_0C = 0;
        } else {
            ((Tag *)packet)->kind = 0x50000000;
            ((Tag *)packet)->address = resource->link;
            ((Tag *)packet)->unknown_08 = 0;
            ((Tag *)packet)->unknown_0C = 0;
        }
        packet += sizeof(Tag);
        if (resource->flags & 0x80000000)
            is_second = 1;
    }
    draw = (DrawPacket *)packet;
    draw->dma_tag = 0x10000013;
    draw->unknown_04 = 0;
    draw->unknown_08 = 0;
    draw->unknown_0C = 0;
    draw->unpack = 0x6C0B403001000404;
    bits = 0;
    if (flags & 0x10)
        bits |= 8;
    if (flags & 0x8080)
        bits |= 0x20;
    if (flags & 0x800)
        bits |= 0x40;
    if (is_second)
        bits |= 0x200;
    if (flags & 0x20) {
        bits |= 0x10;
        level = 128.0f;
    } else {
        level = 255.0f;
    }
    if (flags & 4) {
        if (resource != NULL && resource->flags < 0) {
            bits |= 0x200;
            is_second = 1;
        }
        loops = 0x412;
        draw->first_offset = loops;
        draw->second_offset = loops;
        draw->third_offset = loops;
        loops = 0x30000000;
    } else {
        loops = 0x41;
        draw->first_offset = loops;
        draw->second_offset = loops;
        draw->third_offset = loops;
        loops = 0x20000000;
    }
    draw->first_scale = 1.0f;
    draw->second_scale = 0.33333334f;
    draw->third_scale = 0.5f;
    bits |= (bits << 15) | loops | 0x4000;
    loops = 0x8000;
    draw->first_loops = loops;
    draw->first_bits = bits | 0x18000;
    draw->second_loops = loops;
    draw->second_bits = bits | 0x20000;
    draw->third_loops = loops;
    draw->third_bits = bits | 0x28000;
    target = draw->color;
    alpha = 128.0f;
    if (flags & 0x4000) {
        draw->filter = (flags >> 16) & 7;
        draw->filter_alpha = 255.0f;
        alpha = 255.0f;
    }
    switch (flags & 0x700) {
    case 0x300:
        target[0] = level * (color[0] * D_003A6BE0[0]);
        target[1] = level * (color[1] * D_003A6BE0[1]);
        target[2] = level * (color[2] * D_003A6BE0[2]);
        target[3] = alpha * (color[3] * D_003A6BE0[3]);
        break;
    case 0x200:
        target[0] = D_003A6BE0[0] * level;
        target[1] = D_003A6BE0[1] * level;
        target[2] = D_003A6BE0[2] * level;
        target[3] = D_003A6BE0[3] * alpha;
        break;
    case 0x400:
        target[0] = level;
        target[1] = level;
        target[2] = level;
        target[3] = alpha;
        break;
    default:
        target[0] = color[0] * level;
        target[1] = color[1] * level;
        target[2] = color[2] * level;
        target[3] = color[3] * alpha;
        break;
    }
    draw->ambient[0] = level;
    draw->ambient[1] = level;
    draw->ambient[2] = level;
    draw->ambient[3] = alpha;
    if (!(flags & 0x8080)) {
        draw->effect.value = 0;
    } else if (flags & 0x80) {
        draw->effect.fog.distance = D_00427ED8;
        draw->effect.fog.red = D_00427930;
        draw->effect.fog.green = D_0042792C;
        draw->effect.fog.blue = D_00427928;
        draw->fog_color = D_00427EDC;
    } else if (flags & 0x8000) {
        draw->effect.value = D_00427EE0;
        draw->fog_color = D_00427EE4;
    }
    draw->unknown_C8 = 0;
    draw->direct = 0x50000007;
    draw->gif_tag = 0x1000000000008006;
    draw->gif_registers = 0xE;
    draw->clamp = 1;
    draw->clamp_register = 0x46;
    if (flags & 0x1000)
        draw->test = D_00427918 | 1;
    else
        draw->test = D_00427918;
    if (flags & 0x20000000)
        draw->blend = D_003A6BC0[0];
    else
        draw->blend = blend;
    draw->texture = texture;
    draw->fog_color_register = 0x3D;
    if (!is_second) {
        draw->test_register = 0x47;
        draw->blend_register = 0x42;
        draw->texture_register = 8;
    } else {
        draw->test_register = 0x48;
        draw->blend_register = 0x43;
        draw->texture_register = 9;
    }
    if (resource != NULL) {
        ImageObject *object = resource->object;
        if (!(flags & 0x4000)) {
            draw->sampling.both = object->sampling.both;
        } else {
            draw->sampling.part.value = object->sampling.part.value | ((u64)0x18 << 32);
            draw->sampling.part.register_id = object->sampling.part.register_id;
        }
    } else {
        draw->sampling.part.value = texture;
        draw->sampling.part.register_id = 8;
    }
    packet = (u8 *)(draw + 1);
    callback = D_00434724[0];
    if (callback != NULL)
        callback(draw, resource, 0);

    D_00427F00 = packet;
    D_00427EFC = packet + 0x10;
    if (D_00427F08 != 0) {
        ((VertexPacket *)packet)->dma_tag = 0x10000003;
        if (D_00427F0C == NULL)
            D_00427F0C = D_00427EF8;
    } else {
        ((VertexPacket *)packet)->dma_tag = 0x60000003;
    }
    ((VertexPacket *)packet)->unknown_04 = 0;
    ((VertexPacket *)packet)->unknown_08 = 0;
    ((VertexPacket *)packet)->unknown_0C = 0;
    ((VertexPacket *)packet)->unknown_10 = 0;
    ((VertexPacket *)packet)->unknown_14 = 0;
    ((VertexPacket *)packet)->unpack = 0x6C01C00001000404;
    if (is_strip)
        ((VertexPacket *)packet)->is_strip = 1;
    else
        ((VertexPacket *)packet)->is_strip = 0;
    ((VertexPacket *)packet)->unknown_24 = 0;
    ((VertexPacket *)packet)->start = 0x14000008;
    ((VertexPacket *)packet)->unknown_34 = 0;
    ((VertexPacket *)packet)->unknown_38 = 0;
    ((VertexPacket *)packet)->unknown_3C = 0;
    packet += sizeof(VertexPacket);
    D_00427EF0 = 7;
    D_00427F10 = 3;
    D_00427F14 = 1;
    D_00427F18 = 0;
    D_00427F1C = is_strip;
    D_00427EA8 = packet;
}
