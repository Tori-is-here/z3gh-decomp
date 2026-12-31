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
    TextureSampling clamp;
    s32 test, unknown_F4;
    u64 test_register;
    u64 blend, blend_register;
    TextureSampling texture;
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

typedef struct Node {
    u32 flags, second_flags;
    s32 image, second_image;
    Vector center;
    Vector ambient;
    Vector color;
    u128 clamp;
    u64 texture, texture_register;
    u64 blend, blend_register;

    union {
        u128 both;
        u64 value;
    } second_texture;

    u64 second_blend, second_blend_register;
    u32 geometry[1];
} Node;

typedef union LinkTag {
    u128 both;

    struct {
        u32 kind, address;
        u64 unknown_08;
    } part;
} LinkTag;

typedef struct Context {
    u8 unknown_00[0x40];
} Context;

extern s32 D_00427918[2];
extern s32 D_00427EDC, D_00427EE0, D_00427EE4, D_00427EE8, D_00427F20, D_00428018;
extern f32 D_00427928, D_0042792C, D_00427930, D_00427ED8;
extern u32 g_mode_render_context_reset_word_00427EB8;
extern u8 *D_00427EA8;
extern f32 D_003A6BE0[4];
extern u64 D_003A6BC0[2], D_003A6BD0[2];
extern State D_00412480;
extern Vector D_00412500[], D_00412590[], D_004125A0[], D_004125B0[], D_004125C0[];
extern u8 D_00413120[];
extern LinkTag D_00434540;
extern Context D_004364C0[];
extern void (*D_00434724[])(DrawPacket *, Resource *, Resource *);
extern s32 append_cached_render_state_packet(u8 **, s32, u32);
extern s32 get_or_update_render_resource_state(u32, s32, s32, s32, Resource **, s32);
extern void *find_context_resource_record(Context *, u32);
extern void append_resource_state_tag_words(u8 **, Resource *, s32);

static inline void copy_state(State *target, State *source)
{
    s32 count;

    asm volatile {
        addiu count, zero, 7
        lqc2 vf1, 0(source)
        lqc2 vf2, 16(source)
    loop:
        addiu count, count, -1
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
        bnez count, loop
        nop
        sqc2 vf1, 0(target)
        sqc2 vf2, 16(target)
    }
}

u32 build_transform_resource_packets(Node *node, u32 kept, u32 set)
{
    u8 *packet;
    Resource *first_resource, *second_resource;
    u32 result;
    s32 is_swapped;
    DrawPacket *first_draw;
    Resource *resource;
    DrawPacket *draw, *second_draw;
    u32 first_flags, second_flags, flags;
    s32 first_loaded, second_loaded, pass, index;
    s32 is_second, bits, loops;
    f32 level, alpha;
    f32 *target;
    Vector *color;
    void (*callback)(DrawPacket *, Resource *, Resource *);

    packet = D_00427EA8;
    pass = 0;
    first_flags = set | (node->flags & kept);
    second_flags = set | (node->second_flags & kept);
    copy_state((State *)packet, &D_00412480);
    D_00434540.part.kind = 0x3000001E;
    D_00434540.part.address = (u32)packet & 0x0FFFFFFF;
    D_00434540.part.unknown_08 = 0;
    color = &node->color;
    if (D_00427EE8 == 0) {
        {
            Vector *target = &((State *)packet)->rows[5];
            Vector *light = D_00412590;
            Vector *material = color;

            asm volatile {
                lqc2 vf1, 0(light)
                lqc2 vf2, 0(material)
                vmul.xyzw vf1, vf1, vf2
                sqc2 vf1, 0(target)
            }
        }
        {
            Vector *target = &((State *)packet)->rows[6];
            Vector *light = D_004125A0;
            Vector *material = color;

            asm volatile {
                lqc2 vf1, 0(light)
                lqc2 vf2, 0(material)
                vmul.xyzw vf1, vf1, vf2
                sqc2 vf1, 0(target)
            }
        }
        {
            Vector *target = &((State *)packet)->rows[7];
            Vector *light = D_004125B0;
            Vector *material = color;

            asm volatile {
                lqc2 vf1, 0(light)
                lqc2 vf2, 0(material)
                vmul.xyzw vf1, vf1, vf2
                sqc2 vf1, 0(target)
            }
        }
        {
            Vector *target = &((State *)packet)->rows[8];
            Vector *light = D_00412500;
            Vector *material = &node->ambient;

            asm volatile {
                lqc2 vf1, 0(light)
                lqc2 vf2, 0(material)
                vmul.xyzw vf1, vf1, vf2
                sqc2 vf1, 0(target)
            }
        }
    } else if (D_00427EE8 == 1) {
        {
            Vector *target = &((State *)packet)->rows[17];
            Vector *light = D_00412590;
            Vector *material = color;

            asm volatile {
                lqc2 vf1, 0(light)
                lqc2 vf2, 0(material)
                vmul.xyzw vf1, vf1, vf2
                sqc2 vf1, 0(target)
            }
        }
        {
            Vector *target = &((State *)packet)->rows[18];
            Vector *light = D_004125A0;
            Vector *material = color;

            asm volatile {
                lqc2 vf1, 0(light)
                lqc2 vf2, 0(material)
                vmul.xyzw vf1, vf1, vf2
                sqc2 vf1, 0(target)
            }
        }
        {
            Vector *target = &((State *)packet)->rows[19];
            Vector *light = D_004125B0;
            Vector *material = color;

            asm volatile {
                lqc2 vf1, 0(light)
                lqc2 vf2, 0(material)
                vmul.xyzw vf1, vf1, vf2
                sqc2 vf1, 0(target)
            }
        }
        {
            Vector *target = &((State *)packet)->rows[20];
            Vector *light = D_004125C0;
            Vector *material = &node->ambient;

            asm volatile {
                lqc2 vf1, 0(light)
                lqc2 vf2, 0(material)
                vmul.xyzw vf1, vf1, vf2
                sqc2 vf1, 0(target)
            }
        }
    }
    packet += sizeof(State);
    is_swapped = 0;
    first_loaded = 0;
    first_resource = NULL;
    if (node->image != -1 && !(first_flags & 0x10000000)) {
        first_loaded = get_or_update_render_resource_state(g_mode_render_context_reset_word_00427EB8,
                                                           node->image, 0, 1, &first_resource, 0);
    }
    second_loaded = 0;
    second_resource = NULL;
    if (node->second_image != -1 && !(second_flags & 0x10000000)) {
        second_loaded = get_or_update_render_resource_state(g_mode_render_context_reset_word_00427EB8,
                                                            node->second_image, 0, 1, &second_resource, 0);
        if (first_resource != NULL &&
            find_context_resource_record(&D_004364C0[g_mode_render_context_reset_word_00427EB8],
                                         node->image + D_00428018) == NULL) {
            is_swapped = 1;
            first_loaded = get_or_update_render_resource_state(g_mode_render_context_reset_word_00427EB8,
                                                               node->image, 0, 1, &first_resource, 0);
        }
    }
    if ((first_flags & 0x2000) || (first_flags & 9) != 9)
        first_flags &= ~0x4000;
    flags = first_flags;
    resource = first_resource;
build:
    draw = (DrawPacket *)packet;
    draw->dma_tag = 0x60000013;
    draw->unknown_04 = 0;
    draw->unknown_08 = 0;
    draw->unknown_0C = 0;
    draw->unpack = 0x6C0B403001000404;
    is_second = 0;
    bits = 0;
    if (flags & 0x10)
        bits |= 8;
    if (flags & 0x8080)
        bits |= 0x20;
    if (flags & 0x800)
        bits |= 0x40;
    level = 255.0f;
    if (flags & 0x20) {
        bits |= 0x10;
        level = 128.0f;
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
    if (flags & 8) {
        switch (flags & 0x700) {
        case 0x200:
        case 0x300:
            target[0] = D_003A6BE0[0] * level;
            target[1] = D_003A6BE0[1] * level;
            target[2] = D_003A6BE0[2] * level;
            target[3] = D_003A6BE0[3] * alpha;
            break;
        default:
            target[0] = level;
            target[1] = level;
            target[2] = level;
            target[3] = alpha;
            break;
        }
    } else {
        switch (flags & 0x700) {
        case 0x200:
            target[0] = D_003A6BE0[0] * level;
            target[1] = D_003A6BE0[1] * level;
            target[2] = D_003A6BE0[2] * level;
            target[3] = D_003A6BE0[3] * alpha;
            break;
        case 0x300:
            target[0] = level * (((f32 *)&node->color)[0] * D_003A6BE0[0]);
            target[1] = level * (((f32 *)&node->color)[1] * D_003A6BE0[1]);
            target[2] = level * (((f32 *)&node->color)[2] * D_003A6BE0[2]);
            target[3] = alpha * (((f32 *)&node->color)[3] * D_003A6BE0[3]);
            break;
        default:
            target[0] = ((f32 *)&node->color)[0] * level;
            target[1] = ((f32 *)&node->color)[1] * level;
            target[2] = ((f32 *)&node->color)[2] * level;
            target[3] = ((f32 *)&node->color)[3] * alpha;
            break;
        }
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
    draw->clamp.both = node->clamp;
    if (flags & 0x1000)
        draw->test = D_00427918[is_second] | 1;
    else
        draw->test = D_00427918[is_second];
    draw->test_register = is_second + 0x47;
    draw->fog_color_register = 0x3D;
    if (resource != NULL) {
        ImageObject *object = resource->object;
        if (!(flags & 0x4000)) {
            draw->sampling.both = object->sampling.both;
        } else {
            draw->sampling.part.value = object->sampling.part.value | ((u64)0x18 << 32);
            draw->sampling.part.register_id = object->sampling.part.register_id;
        }
    } else {
        draw->sampling.both = node->clamp;
    }
    if (pass == 0) {
        if (!(flags & 0x20000000))
            draw->blend = node->blend;
        else
            draw->blend = D_003A6BC0[is_second];
        draw->blend_register = is_second + 0x42;
        if (!(flags & 0x8000000))
            draw->texture.part.value = node->texture;
        else
            draw->texture.part.value = D_003A6BD0[is_second];
        draw->texture.part.register_id = is_second + 8;
        packet = (u8 *)(draw + 1);
        first_draw = draw;
        if (second_resource != NULL) {
            pass = 1;
            if ((second_flags & 0x2000) || (second_flags & 9) != 9)
                second_flags &= ~0x4000;
            flags = second_flags;
            resource = second_resource;
            goto build;
        }
    } else {
        if (!(flags & 0x20000000))
            draw->blend = node->second_blend;
        else
            draw->blend = D_003A6BC0[is_second];
        draw->blend_register = is_second + 0x42;
        draw->texture.both = node->second_texture.both;
        if (!(flags & 0x8000000))
            draw->texture.part.value = node->second_texture.value;
        else
            draw->texture.part.value = D_003A6BD0[is_second];
        draw->texture.part.register_id = is_second + 8;
        packet = (u8 *)(draw + 1);
        second_draw = draw;
    }
    result = (u32)packet & 0x0FFFFFFF;
    resource = first_resource;
    draw = first_draw;
    flags = first_flags;
    pass = 0;
link:
    index = append_cached_render_state_packet(&packet, 7, flags);
    if (index >= 0) {
        {
            LinkTag *target = (LinkTag *)packet;
            LinkTag *source = &D_00434540;

            *target = *source;
        }
        packet += sizeof(Tag);
    } else {
        ((Tag *)packet)->kind = 0x30000004;
        ((Tag *)packet)->address = (u32)D_00413120;
        ((Tag *)packet)->unknown_08 = 0;
        ((Tag *)packet)->unknown_0C = 0;
        packet += sizeof(Tag);
    }
    callback = D_00434724[0];
    if (callback != NULL)
        callback(draw, first_resource, second_resource);
    if (pass == 0) {
        if (!is_swapped) {
            if (first_resource != NULL)
                append_resource_state_tag_words(&packet, first_resource, first_loaded);
            if (second_resource != NULL)
                append_resource_state_tag_words(&packet, second_resource, second_loaded);
        } else {
            append_resource_state_tag_words(&packet, second_resource, second_loaded);
            append_resource_state_tag_words(&packet, first_resource, first_loaded);
        }
    }
    if (pass == 0 && second_resource != NULL) {
        ((Tag *)packet)->kind = 0x50000000;
        ((Tag *)packet)->address = second_resource->link;
        ((Tag *)packet)->unknown_08 = 0;
        ((Tag *)packet)->unknown_0C = 0;
        packet += sizeof(Tag);
        ((Tag *)packet)->kind = 0x50000000;
        ((Tag *)packet)->address = (u32)second_draw & 0x0FFFFFFF;
        ((Tag *)packet)->unknown_08 = 0;
        ((Tag *)packet)->unknown_0C = 0;
        packet += sizeof(Tag);
    }
    if (resource != NULL) {
        ((Tag *)packet)->kind = 0x50000000;
        ((Tag *)packet)->address = resource->link;
        ((Tag *)packet)->unknown_08 = 0;
        ((Tag *)packet)->unknown_0C = 0;
        packet += sizeof(Tag);
    }
    ((Tag *)packet)->kind = 0x50000000;
    ((Tag *)packet)->address = (u32)draw & 0x0FFFFFFF;
    ((Tag *)packet)->unknown_08 = 0;
    ((Tag *)packet)->unknown_0C = 0;
    packet += sizeof(Tag);
    if (pass == 0 && second_resource != NULL && D_00427F20 == 0) {
        if (index != -1) {
            ((Tag *)packet)->kind = 0x50000000;
            ((Tag *)packet)->address = (u32)node->geometry;
            ((Tag *)packet)->unknown_08 = 0;
            ((Tag *)packet)->unknown_0C = 0;
            packet += sizeof(Tag);
        }
        resource = second_resource;
        draw = second_draw;
        flags = second_flags;
        pass = 1;
        goto link;
    }
    if (index != -1) {
        ((Tag *)packet)->kind = 0x50000000;
        ((Tag *)packet)->address = (u32)node->geometry;
        ((Tag *)packet)->unknown_08 = 0;
        ((Tag *)packet)->unknown_0C = 0;
        packet += sizeof(Tag);
    }
    ((Tag *)packet)->kind = 0x20000000;
    ((Tag *)packet)->address = 0;
    ((Tag *)packet)->unknown_08 = 0;
    ((Tag *)packet)->unknown_0C = 0;
    packet += sizeof(Tag);
    D_00427EA8 = packet;
    return result;
}
