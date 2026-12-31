#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Color {
    u8 red, green, blue, alpha;
} Color;

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct RenderState {
    Vector position;
    Vector color;
    Color offset;
    u8 unknown_24[12];
    f32 position_scale[2];
    f32 scale[2];
    f32 angle;
} RenderState;

typedef struct Effect {
    s32 flags;
    s16 scale_count, scale_length;
    s16 position_count, position_length;
    s16 color_count, color_length;
    u8 unknown_10[8];
    void *scale_keys, *scale_values;
    void *position_keys, *position_values;
    void *color_keys, *color_values;
} Effect;

typedef struct PositionValue {
    Vector position;
    f32 unknown_10[4];
} PositionValue;

typedef struct ColorValue {
    Vector color;
    Color offset;
    s32 mode;
    f32 color_ease, offset_ease;
} ColorValue;

typedef struct ScaleValue {
    f32 position_scale[2];
    f32 scale[2];
    f32 angle;
    f32 eases[3];
} ScaleValue;

extern RenderState *D_004282C0;
extern s32 *D_004282C4;
extern void lookup_phase_sine_cosine(u32, f32 *, f32 *);
extern void func_0022D1B0(f32, Effect *, ColorValue *, s32);
extern void func_0022DE30(f32, Effect *, PositionValue *, s32);
extern void sample_render_effect_scale(f32, Effect *, ScaleValue *, s32);

static inline f32 get_position_time(f32 time, Effect *effect)
{
    f32 length;

    if (effect == NULL || effect->position_keys == NULL)
        return 0.0f;
    if (effect->flags & 2) {
        s32 length = effect->position_length;
        s32 whole = time;
        s32 left = whole % length;
        f32 start = whole;
        f32 rest = time - start;

        return (f32)left + rest;
    }
    length = effect->position_length;
    if (time >= length)
        return length;
    return time;
}

static inline f32 get_color_time(f32 time, Effect *effect)
{
    f32 length;

    if (effect == NULL || effect->color_keys == NULL)
        return 0.0f;
    if (effect->flags & 4) {
        s32 length = effect->color_length;
        s32 whole = time;
        s32 left = whole % length;
        f32 start = whole;
        f32 rest = time - start;

        return (f32)left + rest;
    }
    length = effect->color_length;
    if (time >= length)
        return length;
    return time;
}

static inline f32 get_scale_time(f32 time, Effect *effect)
{
    f32 length;

    if (effect == NULL)
        return 0.0f;
    if (effect->flags & 1) {
        s32 whole = time;

        return (f32)(whole % effect->scale_length) + (time - (f32)whole);
    }
    length = effect->scale_length;
    if (time >= length)
        return length;
    return time;
}

static inline s16 get_phase(f32 angle)
{
    return 32768.0f * angle / 180.0f;
}

static inline void add_position(RenderState *state, Vector *offset)
{
    f32 sine;
    f32 cosine;
    f32 x;
    f32 y;

    lookup_phase_sine_cosine(get_phase(D_004282C0->angle), &sine, &cosine);
    x = offset->x * cosine - offset->y * sine;
    y = offset->x * sine + offset->y * cosine;
    state->position.x += state->position_scale[0] * x;
    state->position.y += state->position_scale[1] * y;
    state->position.z += offset->z;
}

static inline u8 add_saturated(u8 a, u8 b)
{
    s32 sum = a + b;

    return sum > 255 ? 255 : sum;
}

static inline void add_color(Color *color, Color old, Color added)
{
    u8 red = add_saturated(old.red, added.red);
    u8 green = add_saturated(old.green, added.green);
    u8 blue = add_saturated(old.blue, added.blue);
    u8 alpha = add_saturated(old.alpha, added.alpha);

    color->red = red;
    color->green = green;
    color->blue = blue;
    color->alpha = alpha;
}

void apply_render_effect(Effect *effect, Vector *position, ColorValue *color, f32 *scale, f32 time)
{
    RenderState *state = D_004282C0;

    if (!(*D_004282C4 & 1)) {
        if ((effect->flags & 0x10) && position != NULL) {
            add_position(state, position);
        } else if (effect->position_keys != NULL) {
            PositionValue value;

            func_0022DE30(get_position_time(time, effect), effect, &value, -1);
            add_position(state, &value.position);
        }
    }
    if (!(*D_004282C4 & 2)) {
        if ((effect->flags & 0x20) && color != NULL) {
            vu_multiply(&state->color, &state->color, color);
            add_color(&state->offset, state->offset, color->offset);
        } else if (effect->color_keys != NULL) {
            ColorValue value;

            func_0022D1B0(get_color_time(time, effect), effect, &value, -1);
            vu_multiply(&state->color, &state->color, &value);
            add_color(&state->offset, state->offset, value.offset);
        }
    }
    if (!(*D_004282C4 & 4)) {
        if ((effect->flags & 8) && scale != NULL) {
            state->scale[0] *= scale[0];
            state->scale[1] *= scale[1];
            state->angle += scale[2];
        } else if (effect->scale_keys != NULL) {
            ScaleValue value;

            sample_render_effect_scale(get_scale_time(time, effect), effect, &value, -1);
            state->position_scale[0] *= value.position_scale[0];
            state->position_scale[1] *= value.position_scale[1];
            state->scale[0] *= value.scale[0];
            state->scale[1] *= value.scale[1];
            state->angle += value.angle;
        }
    }
}
