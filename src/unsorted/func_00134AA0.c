#include "m2c_prelude.h"

typedef struct Vector {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vector;

typedef struct State {
    Vector rows[30];
} State;

typedef struct DrawPacket {
    u32 dma_tag, unknown_04, unknown_08, unknown_0C;
    u64 unpack;
    u32 first_loops, first_bits;
    s32 first_offset, unknown_24;
    u32 second_loops, second_bits;
    s32 second_offset, unknown_34;
    u32 third_loops, third_bits;
    s32 third_offset;
    f32 half;
    f32 color[4];

    union {
        struct {
            f32 distance, red, green, blue;
        } fog;

        s32 value;
    } effect;

    s32 unknown_68;
    u32 direct;
    u64 gif_tag, gif_registers;
    u64 clamp, clamp_register;
    s32 test;
    s32 unknown_94;
    u64 test_register;
    s64 blend;
    u64 blend_register;
    s32 fog_color, unknown_B4;
    u64 fog_color_register;
} DrawPacket;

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

void func_00134AA0(s32 is_strip, s32 flags, f32 *color, s64 blend)
{
    u8 *packet;
    DrawPacket *draw;
    s32 allowed, forced, bits, loops;
    f32 *target;

    flush_render_packet_batch();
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
    packet = D_00427EA8;
    D_00427EF8 = packet;
    append_cached_render_state_packet(&packet, 3, flags);
    {
        Vector *matrix = D_00412490;

        asm volatile {
            sqc2 vf28, 0(matrix)
            sqc2 vf29, 0x10(matrix)
            sqc2 vf30, 0x20(matrix)
            sqc2 vf31, 0x30(matrix)
        }
    }
    D_00427F04 = packet;
    ((u32 *)packet)[0] = 0x1000001E;
    ((u32 *)packet)[1] = 0;
    ((u32 *)packet)[2] = 0;
    ((u32 *)packet)[3] = 0;
    packet += 0x10;
    copy_state((State *)packet, &D_00412480);
    packet += sizeof(State);

    draw = (DrawPacket *)packet;
    draw->dma_tag = 0x1000000B;
    draw->unknown_04 = 0;
    draw->unknown_08 = 0;
    draw->unknown_0C = 0;
    draw->unpack = 0x6C05403001000404;
    bits = 0;
    if (flags & 0x10)
        bits |= 8;
    loops = 0x41;
    if (flags & 0x8080)
        bits |= 0x20;
    if (flags & 0x800)
        bits |= 0x40;
    bits |= (bits << 15) | 0x20004000;
    draw->first_offset = loops;
    draw->second_offset = loops;
    draw->third_offset = loops;
    draw->half = 0.5f;
    loops = 0x8000;
    draw->first_loops = loops;
    draw->first_bits = bits | 0x8000;
    draw->second_loops = loops;
    draw->second_bits = bits | 0x10000;
    draw->third_loops = loops;
    draw->third_bits = bits | 0x8000;
    target = draw->color;
    switch (flags & 0x700) {
    case 0x300:
        target[0] = 255.0f * (color[0] * D_003A6BE0[0]);
        target[1] = 255.0f * (color[1] * D_003A6BE0[1]);
        target[2] = 255.0f * (color[2] * D_003A6BE0[2]);
        target[3] = 128.0f * (color[3] * D_003A6BE0[3]);
        break;
    case 0x200:
        target[0] = 255.0f * D_003A6BE0[0];
        target[1] = 255.0f * D_003A6BE0[1];
        target[2] = 255.0f * D_003A6BE0[2];
        target[3] = 128.0f * D_003A6BE0[3];
        break;
    case 0x400:
        target[0] = 255.0f;
        target[1] = 255.0f;
        target[2] = 255.0f;
        target[3] = 128.0f;
        break;
    default:
        target[0] = 255.0f * color[0];
        target[1] = 255.0f * color[1];
        target[2] = 255.0f * color[2];
        target[3] = 128.0f * color[3];
        break;
    }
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
    draw->unknown_68 = 0;
    draw->direct = 0x50000005;
    draw->gif_tag = 0x1000000000008004;
    draw->gif_registers = 0xE;
    draw->clamp = 1;
    draw->clamp_register = 0x46;
    if (flags & 0x1000)
        draw->test = D_00427918 | 1;
    else
        draw->test = D_00427918;
    draw->test_register = 0x47;
    draw->blend = blend;
    draw->blend_register = 0x42;
    draw->fog_color_register = 0x3D;
    packet = (u8 *)(draw + 1);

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
    D_00427EF0 = 3;
    D_00427F10 = 3;
    D_00427F14 = 1;
    D_00427F18 = 0;
    D_00427F1C = is_strip;
    D_00427EA8 = packet;
}
