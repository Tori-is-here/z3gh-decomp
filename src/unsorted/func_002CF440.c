#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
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

typedef struct Segment {
    Vector start;
    Vector end;
    u8 unknown_20[0x18];
    struct Segment *earlier;
    u8 unknown_3C[0x14];
} Segment;

typedef struct Trail {
    u8 unknown_000[0xF00];
    Segment end;
    u8 unknown_F50[0x28];
    Segment *latest;
    u8 unknown_F7C[4];
} Trail;

typedef struct Settings {
    u8 unknown_00[0x10];
    u128 color;
    u8 unknown_20[0x18];
    f32 head_size;
    f32 head_distance;
    u8 unknown_40[0x10];
    f32 opacity;
    u8 unknown_54[0x2C];
    s16 has_head;
    u8 unknown_82[6];
    s16 bank;
    s16 number;
} Settings;

typedef struct Effect {
    Settings *settings;
    u8 unknown_04[4];
    Vector *eye;
    u8 unknown_0C[8];
    u8 *character;
    u8 unknown_18[8];
    f32 time;
    u8 unknown_24[4];
    f32 duration;
    f32 fade;
    s64 tail_mode;
    u8 unknown_38[6];
    s16 slot;
    s32 count;
    s32 left;
    s32 head_picture;
    s32 tail_picture;
    s64 head_mode;
} Effect;

extern u8 *g_shared_state_mask_context;
extern u8 *func_0020D630(s32, s32, s32);
extern s32 func_0020D360(s32, s32, s32);
extern void set_resource_translation_context(u8 *, s32);
extern void queue_zbuf_register_update(u32, u32);
extern void func_00135CA0(s32, s32, s32, const void *, s32, s64, s32);
extern void func_00135140(s32, s32, const void *, s32, s64, s32);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, void *, const void *);
extern void func_00136CE0(const void *, const void *);
extern void func_001367F0(const void *, const void *, const void *);
extern void flush_render_packet_batch(void);
extern void func_002CF310(Segment *, Effect *, void *);
#pragma opt_lifetimes off

/* Draws the head and the segments of a ribbon that follows a character. */
void func_002CF440(Effect *effect)
{
    Trail *trail;
    Segment *segment;
    Settings *settings;
    Segment *end;
    s32 side;
    s32 i = 0;
    trail = &((Trail *)g_shared_state_mask_context)[effect->slot];
    settings = effect->settings;
    end = &trail->end;
    side = *(s32 *)(effect->character + 0x1350);
    segment = trail->latest;
    if (segment->earlier == end)
        return;
    {
        u8 *texture_data = func_0020D630(side, settings->bank, settings->number);
        set_resource_translation_context(texture_data, func_0020D360(side, settings->bank, settings->number));
    }
    {
        Color texture = {{0.0f, 0.0f, 1.0f, 1.0f}};
        Color color;
        Vector points[4];
        Vector position;
        Vector size;
        Vector direction;
        f32 fade;
        *(u128 *)&color = settings->color;
        if (effect->time <= 0.0f)
            return;
        fade = 1.0f;
        if (effect->time < effect->duration) {
            f32 amount = effect->time / effect->duration;
            fade = amount * amount;
        }
        effect->fade = fade;
        color.v[3] = settings->opacity * fade;
        queue_zbuf_register_update(0, 1);
        if (settings->has_head) {
            func_00135CA0(1, 0xC21, 0, &texture, effect->head_picture, effect->head_mode, 0);
            vu_subtract(&direction, effect->eye, &segment->start);
            scale_normalize_xyz_copy_and_return_length(settings->head_distance, &direction, &direction);
            vu_add(&position, &segment->start, &direction);
            size.x = settings->head_size;
            size.y = settings->head_size;
            size.z = 0.0f;
            size.w = 1.0f;
            func_00136CE0(&position, &size);
            flush_render_packet_batch();
        }
        func_00135140(1, 0x836, &color, effect->tail_picture, effect->tail_mode, 0);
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
        func_001367F0(&segment->start, &color, &points[0]);
        func_001367F0(&segment->end, &color, &points[1]);
        func_001367F0(&segment->start, &color, &points[2]);
        func_001367F0(&segment->end, &color, &points[3]);
        segment = segment->earlier;
        color.v[3] = settings->opacity;
        for (; segment != end; segment = segment->earlier) {
            effect->left = effect->count - (i + 2);
            func_002CF310(segment, effect, &color);
            i++;
        }
        flush_render_packet_batch();
        queue_zbuf_register_update(0, 0);
    }
}
