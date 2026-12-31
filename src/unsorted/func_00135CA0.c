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
    u32 loops, bits;
    s32 offset, unknown_24;
    f32 image_area[2][4];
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

typedef struct Matrix {
    Vector rows[4];
} Matrix;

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
extern f32 D_004346C0[], D_004346C4[], D_004346D0[], D_004346D4[], D_004346D8[], D_004346DC[];
extern s8 D_00428078;
extern Matrix D_00434550;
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

void func_00135CA0(s32 is_strip, s32 flags, f32 *color, f32 *area, s32 image, s64 blend, s64 texture)
{
    u8 *packet;
    Resource *resource;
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
    D_00427EF4 = flags;
    D_00427EF8 = packet;
    append_cached_render_state_packet(&packet, 5, flags);
    store_matrix(D_00412490);
    D_00427F04 = packet;
    ((Tag *)packet)->kind = 0x1000001E;
    ((Tag *)packet)->address = (u32)packet;
    ((Tag *)packet)->unknown_08 = 0;
    ((Tag *)packet)->unknown_0C = 0;
    packet += sizeof(Tag);
    {
        State *state = (State *)packet;
        copy_state((State *)packet, &D_00412480);
        state->rows[5].x = D_004346D8[0] + D_004346C0[0] * D_004346D0[0];
        if (D_00428078)
            state->rows[5].y = D_004346DC[0] + 0.5f * (D_004346C4[0] * D_004346D4[0]);
        else
            state->rows[5].y = D_004346DC[0] + D_004346C4[0] * D_004346D4[0];
        state->rows[5].z = 0.0f;
        state->rows[5].w = 0.0f;
        state->rows[6].x = D_004346D8[0] - D_004346C0[0] * D_004346D0[0];
        if (D_00428078)
            state->rows[6].y = D_004346DC[0] - 0.5f * (D_004346C4[0] * D_004346D4[0]);
        else
            state->rows[6].y = D_004346DC[0] - D_004346C4[0] * D_004346D4[0];
        state->rows[6].z = 0.0f;
        state->rows[6].w = 0.0f;
        *(Matrix *)&state->rows[17] = D_00434550;
    }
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
    bits = 6;
    if (flags & 0x10)
        bits |= 8;
    if (flags & 0x20)
        bits |= 0x10;
    if (flags & 0x8080)
        bits |= 0x20;
    if (flags & 0x800)
        bits |= 0x40;
    if (is_second)
        bits |= 0x200;
    draw->offset = 0x412412;
    draw->loops = 0x8000;
    draw->bits = (bits << 15) | 0x60004000;
    target = draw->image_area[0];
    if (area != NULL) {
        target[0] = area[0];
        target[1] = area[1];
        target[2] = 1.0f;
        target[3] = 0.0f;
        target[4] = area[2];
        target[5] = area[3];
        target[6] = 1.0f;
        target[7] = 0.0f;
    } else {
        target[0] = 0.0f;
        target[1] = 0.0f;
        target[2] = 1.0f;
        target[3] = 0.0f;
        target[4] = 1.0f;
        target[5] = 1.0f;
        target[6] = 1.0f;
        target[7] = 0.0f;
    }
    target = draw->color;
    level = 255.0f;
    if (flags & 0x20)
        level = 128.0f;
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
    if (flags & 0x80) {
        draw->effect.fog.distance = D_00427ED8;
        draw->effect.fog.red = D_00427930;
        draw->effect.fog.green = D_0042792C;
        draw->effect.fog.blue = D_00427928;
        draw->fog_color = D_00427EDC;
    } else {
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
    D_00427EF0 = 5;
    D_00427F10 = 3;
    D_00427F14 = 1;
    D_00427F18 = 0;
    D_00427F1C = is_strip;
    D_00427EA8 = packet;
}
