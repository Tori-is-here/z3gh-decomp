#include "m2c_prelude.h"
#pragma inline_depth(5)
#include "vector4.h"
#include "vu_inline.h"

typedef struct Drop {
    f32 x, y;
    f32 time;
    struct Drop *next;
    s8 type;
    s8 flags;
    s8 fade;
    s8 old_type;
} Drop;

typedef struct {
    u8 unknown_00[0xE];
    u16 pressed;
    u8 unknown_10[0x5E];
    u16 other_pressed;
    u8 unknown_70[0x48];
} Pad;

typedef struct {
    u8 unknown_00[0x14];
    s32 offsets;
    s32 first;
} Textures;

typedef struct {
    u8 unknown_00[0x24];
    s32 palette;
} Picture;

extern Pad g_pads[];
extern s8 D_00428074;
extern s32 D_0042805C;
extern Textures *D_00428010;
extern s32 D_00428018;
extern s32 D_00428360;
extern Drop *D_00428368[2];
extern s16 D_00428370[2];
extern f32 D_00428374;
extern Drop D_00543510[];
extern Drop D_00543B50;
extern Drop D_00543B70;
extern Textures D_00396860;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern u32 advance_pseudorandom_state(s32);
extern void append_vu_render_record(void *, void *);
extern void emit_tiled_quad_packet(f32, s32, Vector4 *, s32, u64, u64);
extern void flush_render_packet_batch(void);
extern void FlushCache_0010A4E0(s32);
extern void func_001305F0(void);
extern void func_00134600(s32, s32);
extern void func_00137930(s32, void *, s32, u64, u64);
extern void func_00146FC0(s32, s32, s32);
extern void *memcpy(void *, const void *, u32);
extern void *memset(void *, s32, u32);
extern void queue_zbuf_register_update(s32, s32);
extern void set_resource_translation_context(Textures *, s32);
extern u32 update_gs_display_mode(u32);
extern s32 update_render_state_token_pair(s32, u32);

static inline void copy_uv(void *src, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(src)
        sqc2 vf1, 0(dst)
    }
}

static inline void translate(void *position, f32 x, f32 y, f32 z)
{
    u32 a, b, c;

    asm volatile {
        mfc1 a, x
        mfc1 b, y
        mfc1 c, z
        lqc2 vf4, 0(position)
        qmtc2 a, vf1
        qmtc2 b, vf2
        qmtc2 c, vf3
        vaddx.x vf4, vf4, vf1x
        vaddx.y vf4, vf4, vf2x
        vaddx.z vf4, vf4, vf3x
        sqc2 vf4, 0(position)
    }
}

static inline f32 get_difference(f32 a, f32 b)
{
    asm volatile {
        sub.s a, a, b
        abs.s a, a
    }
    return a;
}

static inline s32 is_empty(void *data)
{
    return (data != NULL) ^ 1;
}

static inline void set_position(Drop *drop, f32 x, f32 y)
{
    drop->x = x;
    drop->y = y;
}

static inline void start_drop(Drop *drop)
{
    drop->type = 0;
    drop->time = 0.0f;
    drop->flags = 0x30;
}

static inline void place_drop(Drop *drop)
{
    drop->x = 50.0f + advance_pseudorandom_state(32) % 500;
    drop->y = 100.0f + advance_pseudorandom_state(32) % 350;
}

static inline void separate_drop(Drop *drop)
{
    s32 tries = 5;

    while (tries-- >= 0) {
        s32 is_near = 0;
        Drop *other;

        for (other = D_00543B50.next; other != &D_00543B70; other = other->next) {
            if (drop != other && get_difference(drop->x, other->x) < 32.0f &&
                get_difference(drop->y, other->y) < 32.0f) {
                is_near = 1;
                place_drop(drop);
                break;
            }
        }
        if (!is_near)
            break;
    }
}

static inline Picture *get_picture(Textures *textures, s32 index)
{
    s32 number = index - textures->first;
    return (Picture *)((u8 *)textures + ((s32 *)(textures->offsets + (u32)textures))[number]);
}

static inline u8 *get_palette(Textures *textures, s32 index)
{
    return (u8 *)textures + get_picture(textures, index)->palette;
}

static inline void draw(Vector4 *corners, Vector4 *uvs, Vector4 *color, s32 texture)
{
    func_00137930(0x40001920, color, texture, 0x44,
                  ((s64)(s32)uvs[0].v[0] << 4) | 0xA | ((s64)((s32)uvs[1].v[0] - 1) << 14) |
                      ((s64)(s32)uvs[0].v[1] << 24) | ((s64)((s32)uvs[1].v[1] - 1) << 34));
    append_vu_render_record(&corners[0], &uvs[0]);
    append_vu_render_record(&corners[1], &uvs[1]);
    flush_render_packet_batch();
}

static inline void place(Vector4 *corners, Drop *drop)
{
    translate(&corners[0], drop->x, drop->y, 1000.0f - drop->y);
    translate(&corners[1], drop->x, drop->y, 1000.0f - drop->y);
}

static inline void set_corners(Vector4 *corners, Vector4 *rect)
{
    vu_clear(&corners[0]);
    vu_clear(&corners[1]);
    corners[0].v[0] = rect->v[0];
    corners[0].v[1] = rect->v[1];
    corners[1].v[0] = rect->v[2];
    corners[1].v[1] = rect->v[3];
}

/* The falling drops behind the staff roll: buttons add drops and make them faster. */
void func_00265430(s32 time)
{
    s32 counts[2];
    s32 lengths[11] = {170, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10};
    s32 next[11] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 7};
    f32 rate;
    s32 i;

    rate = D_00428074 == 3 ? 1.2f : 1.0f;
    if (time == 0) {
        memset(D_00543510, 0, 0x640);
        D_00428374 = 0.5f;
        D_00428360 = 1;
        D_00428370[0] = D_00428370[1] = 0;
        D_00543B50.next = D_00543510;
        D_00543510[0].next = &D_00543B70;
        D_00543B70.next = NULL;
        set_position(D_00428368[0] = D_00428368[1] = D_00543510, 500.0f, 400.0f);
        start_drop(D_00428368[0]);
    }
    {
        Vector4 color = {120.0f / 255.0f, 120.0f / 255.0f, 80.0f / 255.0f, 1.0f};

        if (time < 30) {
            color.v[3] = time / 30.0f;
            emit_tiled_quad_packet(0.0f, 0x900, &color, -1, 0x44, 0);
            return;
        }
        if (time < 60) {
            emit_tiled_quad_packet(0.0f, 0x900, &color, -1, 0x44, 0);
            return;
        }
        emit_tiled_quad_packet(0.0f, 0x900, &color, -1, 0x44, 0);
    }
    for (i = 0; i < 2; i++) {
        u32 buttons = g_pads[i].pressed | g_pads[i].other_pressed;
        s32 count = 0;

        while (buttons != 0) {
            if (buttons & 1) {
                D_00428374 += 0.04f * rate;
                count++;
            }
            buttons >>= 1;
        }
        counts[i] = count;
    }
    {
        s32 i;

        for (i = 0; i < 2; i++) {
            Drop *found;
            s32 count;
            s32 limit;

            if (counts[i] != 0)
                D_00428370[i] += (s16)(counts[i] + counts[1 - i] / 2);
            count = D_00428360;
            limit = (count != 0 ? 1 : 10) * 50;
            if (D_00428370[i] >= limit) {
                found = NULL;

                D_00428370[i] -= (s16)limit;
                if (count >= 80) {
                    Drop *drop;
                    Drop *previous;
                    s32 level = 0;

                    do {
                        drop = D_00543B50.next;
                        previous = &D_00543B50;
                        while (drop != &D_00543B70) {
                            if (drop->flags == level) {
                                found = drop;
                                break;
                            }
                            previous = drop;
                            drop = drop->next;
                        }
                        level++;
                    } while (is_empty(found));
                    if (found->next != &D_00543B70) {
                        previous->next = found->next;
                        while (drop->next != &D_00543B70)
                            drop = drop->next;
                        drop->next = found;
                        found->next = &D_00543B70;
                    }
                    found->old_type = found->type;
                    found->type = 11;
                    found->fade = 0;
                    if (count % 80 == 0)
                        found->flags |= 8;
                    D_00428360++;
                } else {
                    Drop *previous;
                    Drop *drop;

                    found = &D_00543510[count];
                    previous = &D_00543B50;
                    D_00428360 = count + 1;
                    for (drop = D_00543B50.next; drop != &D_00543B70; drop = drop->next)
                        previous = drop;
                    previous->next = found;
                    found->next = &D_00543B70;
                    place_drop(found);
                    found->type = 0;
                    found->time = 0.0f;
                    found->flags = (advance_pseudorandom_state(32) % 3 + 1) << 4;
                    found->fade = 0;
                    found->old_type = 0;
                    separate_drop(found);
                }
            }
        }
    }
    {
        f32 low = 0.5f * rate;

        D_00428374 = low + 0.975f * (D_00428374 - low);
        if (D_00428374 < low)
            D_00428374 = low;
        else if (!(D_00428374 <= 4.0f * rate))
            D_00428374 = 4.0f * rate;
    }
    {
        Drop *drop;

        for (drop = D_00543B50.next; drop != &D_00543B70; drop = drop->next) {
            if (drop->type != 11) {
                drop->time += D_00428374;
                if (drop->time >= lengths[drop->type]) {
                    drop->time -= lengths[drop->type];
                    drop->type = next[drop->type];
                }
            } else {
                drop->fade += 1.0f + D_00428374;
                if (drop->fade > 60) {
                    place_drop(drop);
                    drop->type = 0;
                    drop->time = 0.0f;
                    drop->flags |= (drop->flags & 8) ? 1 : 0;
                    drop->flags &= 0xF;
                    drop->flags |= (s8)((advance_pseudorandom_state(32) % 3 + 1) << 4);
                    drop->fade = 0;
                    drop->old_type = 0;
                    separate_drop(drop);
                }
            }
        }
    }
    {
        s32 k;

        for (k = 0; k < 2; k++) {
            if (D_00428368[k] != NULL) {
                s8 type = D_00428368[k]->type;

                D_00428370[k] = 0;
                if (type >= 7)
                    D_00428368[k] = NULL;
            }
        }
    }
    {
        Vector4 splashes[5] = {{-40.0f, -16.0f, 40.0f, 0.0f},
                               {-40.0f, -24.0f, 40.0f, 0.0f},
                               {-40.0f, -32.0f, 40.0f, 0.0f},
                               {-40.0f, -32.0f, 40.0f, 0.0f},
                               {-40.0f, -32.0f, 40.0f, 0.0f}};
        Vector4 splash_uvs[5][2] = {{{0.5f, 0.0f, 0.0f, 0.0f}, {80.5f, 16.0f, 0.0f, 0.0f}},
                                    {{0.5f, 16.0f, 0.0f, 0.0f}, {80.5f, 40.0f, 0.0f, 0.0f}},
                                    {{0.5f, 40.0f, 0.0f, 0.0f}, {80.5f, 72.0f, 0.0f, 0.0f}},
                                    {{0.5f, 72.0f, 0.0f, 0.0f}, {80.5f, 104.0f, 0.0f, 0.0f}},
                                    {{0.5f, 72.0f, 0.0f, 0.0f}, {80.5f, 104.0f, 0.0f, 0.0f}}};
        Vector4 bodies[4] = {{-40.0f, -64.0f, 40.0f, 0.0f},
                             {-40.0f, -72.0f, 40.0f, 0.0f},
                             {-40.0f, -88.0f, 40.0f, 0.0f},
                             {-40.0f, -96.0f, 40.0f, 0.0f}};
        Vector4 body_uvs[7][2] = {{{0.5f, 448.0f, 0.0f, 0.0f}, {80.5f, 512.0f, 0.0f, 0.0f}},
                                  {{0.5f, 288.0f, 0.0f, 0.0f}, {80.5f, 360.0f, 0.0f, 0.0f}},
                                  {{0.5f, 360.0f, 0.0f, 0.0f}, {80.5f, 448.0f, 0.0f, 0.0f}},
                                  {{0.5f, 0.0f, 0.0f, 0.0f}, {80.5f, 96.0f, 0.0f, 0.0f}},
                                  {{0.5f, 96.0f, 0.0f, 0.0f}, {80.5f, 192.0f, 0.0f, 0.0f}},
                                  {{0.5f, 192.0f, 0.0f, 0.0f}, {80.5f, 288.0f, 0.0f, 0.0f}},
                                  {{0.5f, 96.0f, 0.0f, 0.0f}, {80.5f, 192.0f, 0.0f, 0.0f}}};
        u8 saved[0x40] __attribute__((aligned(16)));
        u8 *dst = saved;
        Textures *textures = D_00428010;
        s32 flags = D_00428018;
        s32 first = D_00396860.first;
        s32 other = 2;
        u8 *palette = get_palette(&D_00396860, 0);
        u8 *other_palette = get_palette(&D_00396860, other);
        s32 token;
        s32 is_fading;
        s32 pass;
        Drop *drop;

        memcpy(dst, palette + 0x20, 0x40);
        g_mode_render_context_reset_word_00427EB8 = 1;
        set_resource_translation_context(&D_00396860, 0xFFEE0000);
        func_00134600(0, 0);
        token = update_render_state_token_pair(0, 0x5000D);
        is_fading = 0;
        for (pass = 0; pass < 2; pass++) {
            for (drop = D_00543B50.next; drop != &D_00543B70; drop = drop->next) {
                if ((drop->flags & 1) == pass) {
                    Vector4 color = {1.0f, 1.0f, 1.0f, 1.0f};
                    s32 type;
                    s32 mode;

                    if (is_fading) {
                        if (drop->type != 11)
                            continue;
                        color.v[3] = 1.0f - drop->fade / 60.0f;
                        type = drop->old_type;
                    } else {
                        type = drop->type;
                    }
                    mode = D_0042805C;
                    if (mode & 1)
                        mode = update_gs_display_mode((drop->flags >> 3) | 1);
                    switch (type) {
                    case 0: {
                        Vector4 corners[2];
                        Vector4 uvs[2];
                        s32 frame = drop->time;
                        s32 step = frame / 40;
                        f32 ratio;
                        f32 height;
                        f32 scale;

                        vu_clear(&corners[0]);
                        vu_clear(&corners[1]);
                        vu_clear(&uvs[0]);
                        vu_clear(&uvs[1]);
                        ratio = drop->time / lengths[0];
                        height = -2.0f * (frame % 10 / 5) - 8.0f;
                        corners[0].v[0] = bodies[0].v[0];
                        corners[0].v[1] = height + bodies[0].v[1] * ratio;
                        corners[1].v[0] = bodies[0].v[2];
                        corners[1].v[1] = bodies[0].v[3] + height;
                        place(corners, drop);
                        uvs[0].v[0] = body_uvs[0][0].v[0];
                        uvs[0].v[1] = body_uvs[0][0].v[1];
                        uvs[1].v[0] = body_uvs[0][1].v[0];
                        uvs[1].v[1] =
                            body_uvs[0][0].v[1] + ratio * (body_uvs[0][1].v[1] - body_uvs[0][0].v[1]);
                        draw(corners, uvs, &color, 0);
                        vu_clear(&corners[0]);
                        vu_clear(&corners[1]);
                        {
                            Vector4 *dst = uvs;

                            corners[0].v[0] = splashes[step].v[0];
                            corners[0].v[1] = splashes[step].v[1];
                            corners[1].v[0] = splashes[step].v[2];
                            corners[1].v[1] = splashes[step].v[3];
                            copy_uv(&splash_uvs[step][0], dst);
                            copy_uv(&splash_uvs[step][1], &uvs[1]);
                        }
                        if (frame % 10 / 5)
                            scale = 1.05f;
                        else
                            scale = 1.0f;
                        switch (step) {
                        case 0:
                        case 1:
                        case 2:
                        case 3:
                            corners[0].v[0] *= scale;
                            corners[1].v[0] *= scale;
                            break;
                        case 4:
                            break;
                        }
                        place(corners, drop);
                        draw(corners, uvs, &color, 1);
                        break;
                    }
                    case 1:
                    case 2: {
                        Vector4 corners[2];
                        Vector4 uvs[2];

                        set_corners(corners, &bodies[type]);
                        place(corners, drop);
                        copy_uv(&body_uvs[type][0], &uvs[0]);
                        copy_uv(&body_uvs[type][1], &uvs[1]);
                        draw(corners, uvs, &color, 0);
                        corners[0].v[0] = splashes[3].v[0];
                        corners[0].v[1] = splashes[3].v[1];
                        corners[1].v[0] = splashes[3].v[2];
                        corners[1].v[1] = splashes[3].v[3];
                        place(corners, drop);
                        copy_uv(&splash_uvs[3][0], &uvs[0]);
                        copy_uv(&splash_uvs[3][1], &uvs[1]);
                        draw(corners, uvs, &color, 1);
                        break;
                    }
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 8:
                    case 9:
                    case 10: {
                        Vector4 corners[2];
                        Vector4 uvs[2];
                        s32 step = (type - 3) % 4;

                        set_corners(corners, &bodies[3]);
                        place(corners, drop);
                        copy_uv(&body_uvs[step + 3][0], &uvs[0]);
                        copy_uv(&body_uvs[step + 3][1], &uvs[1]);
                        draw(corners, uvs, &color, 0);
                        corners[0].v[0] = splashes[3].v[0];
                        corners[0].v[1] = splashes[3].v[1];
                        corners[1].v[0] = splashes[3].v[2];
                        corners[1].v[1] = splashes[3].v[3];
                        place(corners, drop);
                        copy_uv(&splash_uvs[3][0], &uvs[0]);
                        copy_uv(&splash_uvs[3][1], &uvs[1]);
                        draw(corners, uvs, &color, 1);
                        break;
                    }
                    }
                    update_gs_display_mode(mode);
                }
            }
            func_001305F0();
            if (pass == 0) {
                memcpy(palette + 0x20, other_palette + 0x20, 0x40);
                FlushCache_0010A4E0(0);
                func_00146FC0(1, 0, 0x2000);
            } else {
                memcpy(palette + 0x20, saved, 0x40);
                FlushCache_0010A4E0(0);
                func_00146FC0(1, 0, 0x2000);
                if (!is_fading) {
                    pass = -1;
                    is_fading = 1;
                    queue_zbuf_register_update(0, 1);
                }
            }
        }
        queue_zbuf_register_update(0, 0);
        memcpy(palette + 0x20, saved, 0x40);
        FlushCache_0010A4E0(0);
        func_00146FC0(1, 0, 0x2000);
        update_render_state_token_pair(0, token);
        set_resource_translation_context(textures, flags);
    }
}
