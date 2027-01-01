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

typedef struct Point {
    Vector position;
    u8 unknown_10[0x28];
    struct Point *earlier;
    u8 unknown_3C[0x14];
} Point;

typedef struct Trail {
    u8 unknown_000[0xF00];
    Point end;
    u8 unknown_F50[0x28];
    Point *latest;
    u8 unknown_F7C[4];
} Trail;

typedef struct Settings {
    u8 unknown_00[0x10];
    u128 color;
    u8 unknown_20[0x18];
    f32 head_size;
    f32 head_distance;
    u8 unknown_40[4];
    f32 tail_size;
    u8 unknown_48[8];
    f32 opacity;
    u8 unknown_54[0x2C];
    s16 has_head;
    u8 unknown_82[6];
    s16 bank;
    s16 number;
    u8 unknown_8C[0x1C];
    f32 tail_distance;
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
    u8 unknown_40[8];
    s32 head_picture;
    s32 tail_picture;
    s64 head_mode;
} Effect;

extern u8 *g_render_data_base;
extern s8 D_00428074;
extern u8 *g_shared_state_mask_context;
extern u8 *func_0020D630(s32, s32, s32);
extern s32 func_0020D360(s32, s32, s32);
extern void set_resource_translation_context(u8 *, s32);
extern void queue_zbuf_register_update(u32, u32);
extern void func_00135CA0(s32, s32, s32, const void *, s32, s64, s32);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, void *, const void *);
extern void func_00136BE0(const void *, const void *, const void *);
extern void flush_render_packet_batch(void);
extern void func_002D01B0(Point *, Effect *, void *, void *);

static inline f32 frame_step(void)
{
    if (g_render_data_base != NULL)
        return *(f32 *)(g_render_data_base + 0x8930);
    return D_00428074 != 3 ? 1.0f : 1.2f;
}

#pragma opt_lifetimes off

/* Draws the head, the tail and the points of a glowing trail. */
void func_002D07A0(Effect *effect)
{
    Trail *trail;
    Point *point;
    Settings *settings;
    Point *end;
    s32 side;
    trail = &((Trail *)g_shared_state_mask_context)[effect->slot];
    settings = effect->settings;
    end = &trail->end;
    side = *(s32 *)(effect->character + 0x1350);
    point = trail->latest;
    if (point->earlier == end)
        return;
    if (effect->time <= 0.0f)
        return;
    {
        Color texture = {{0.0f, 0.0f, 1.0f, 1.0f}};
        Color color;
        Vector position;
        Color size;
        f32 fade;
        Vector direction;
        *(u128 *)&color = settings->color;
        fade = 1.0f;
        if (effect->time < frame_step() * effect->duration) {
            f32 amount = effect->time / (frame_step() * effect->duration);
            fade = amount * amount;
        }
        effect->fade = fade;
        color.v[3] = settings->opacity * fade;
        {
            u8 *texture_data = func_0020D630(side, settings->bank, settings->number);
            set_resource_translation_context(texture_data,
                                             func_0020D360(side, settings->bank, settings->number));
        }
        queue_zbuf_register_update(0, 1);
        if (settings->has_head) {
            func_00135CA0(1, 0xC23, 0, &texture, effect->head_picture, effect->head_mode, 0);
            vu_subtract(&direction, effect->eye, &point->position);
            scale_normalize_xyz_copy_and_return_length(settings->head_distance, &direction, &direction);
            vu_add(&position, &point->position, &direction);
            size.v[0] = settings->head_size * fade;
            size.v[1] = settings->head_size * fade;
            size.v[2] = 0.0f;
            size.v[3] = 1.0f;
            func_00136BE0(&position, &size, &color);
            flush_render_packet_batch();
        }
        size.v[0] = size.v[1] = settings->tail_size * fade;
        size.v[2] = 0.0f;
        size.v[3] = 0.0f;
        func_00135CA0(1, 0xC23, 0, &texture, effect->tail_picture, effect->tail_mode, 0);
        if (settings->tail_distance) {
            vu_subtract(&direction, effect->eye, &point->position);
            scale_normalize_xyz_copy_and_return_length(settings->tail_distance, &direction, &direction);
            {
                Vector *to = &position;
                vu_add(to, &point->position, &direction);
            }
        }
        func_00136BE0(&position, &size, &color);
        for (point = point->earlier; point != end; point = point->earlier)
            func_002D01B0(point, effect, &color, &size);
        flush_render_packet_batch();
        queue_zbuf_register_update(0, 0);
    }
}
