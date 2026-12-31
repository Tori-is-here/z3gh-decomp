#include "m2c_prelude.h"
#include "vector4.h"
#include "vu_inline.h"

typedef struct Point {
    Vector4 position;
    u8 unknown_10[0x20];
    f32 remaining;
    struct Point *earlier;
} Point;

typedef struct Trail {
    u8 unknown_00[0x48];
    f32 scale_start;
    f32 scale_end;
    u8 unknown_50[4];
    f32 alpha_start;
    f32 alpha_end;
    s32 lifetime;
    u8 unknown_60[0x1C];
    s32 subdivisions;
    u8 unknown_80[0x28];
    f32 pull;
} Trail;

typedef struct TrailState {
    const Trail *trail;
    u8 unknown_04[4];
    Vector4 *eye;
    u8 unknown_0C[0x20];
    f32 fade;
} TrailState;

typedef struct Render {
    u8 unknown_0000[0x892C];
    s32 is_paused;
    f32 speed;
    u8 unknown_8934[0x28];
    f32 slow_time;
    u8 unknown_8960[0x24];
    s16 is_frozen;
    u8 unknown_8986[0x16C];
    s8 is_slow;
} Render;

extern Render *g_render_data_base;
extern s8 D_00428074;
extern f32 distance_between_xyz_points(const void *, const void *);
extern void func_00136BE0(const void *, const f32 *, const void *);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, void *, const void *);

static inline void subtract(void *b, void *a, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

static inline void add(void *b, void *a, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

static inline f32 get_speed(void)
{
    if (g_render_data_base)
        return g_render_data_base->speed;
    return D_00428074 != 3 ? 1.0f : 1.2f;
}

static inline s32 is_frozen(void)
{
    return g_render_data_base ? g_render_data_base->is_frozen : 0;
}

static inline s32 is_paused(void)
{
    return g_render_data_base ? g_render_data_base->is_paused : 0;
}

static inline s32 is_slow(void)
{
    if (g_render_data_base)
        return g_render_data_base->is_slow && g_render_data_base->slow_time > 0.0f;
    return 0;
}

/* Draws one stretch of a trail with its points in between, pulled towards the eye and faded when close to it.
 */
void func_002D01B0(Point *point, TrailState *state, Vector4 *color, f32 *scale)
{
    Point *earlier = point->earlier;
    Vector4 position;
    Vector4 offset;
    Vector4 payload;
    const Trail *trail = state->trail;
    s32 i;
    f32 remaining;
    f32 amount;
    f32 distance;
    s32 subdivisions;

    payload.v[0] = color->v[0];
    payload.v[1] = color->v[1];
    payload.v[2] = color->v[2];
    distance = distance_between_xyz_points(state->eye, point);
    if (distance < 30.0f) {
        f32 fade = 1.0f - (30.0f - distance) / 30.0f;
        state->fade = fade * fade;
    }
    subdivisions = trail->subdivisions;
    for (i = 0; i < subdivisions; subdivisions = trail->subdivisions, i++) {
        f32 count = subdivisions + 1;
        f32 next = i + 1;
        f32 ratio = next / count;

        remaining = point->remaining + (-1.0f + ratio) * get_speed();
        amount = remaining / (trail->lifetime * get_speed());
        scale[0] = scale[1] =
            state->fade * (trail->scale_end + amount * (trail->scale_start - trail->scale_end));
        payload.v[3] = color->v[3] =
            state->fade * (trail->alpha_end + amount * (trail->alpha_start - trail->alpha_end));
        position.v[0] = point->position.v[0] - ratio * (point->position.v[0] - earlier->position.v[0]);
        position.v[1] = point->position.v[1] - ratio * (point->position.v[1] - earlier->position.v[1]);
        position.v[2] = point->position.v[2] - ratio * (point->position.v[2] - earlier->position.v[2]);
        position.v[3] = 1.0f;
        if (trail->pull) {
            subtract(&position, state->eye, &offset);
            scale_normalize_xyz_copy_and_return_length(trail->pull, &offset, &offset);
            add(&offset, &position, &position);
        }
        func_00136BE0(&position, scale, &payload);
    }
    if (is_frozen()) {
        if (is_paused())
            remaining = point->remaining - get_speed();
        else
            remaining = point->remaining -= get_speed();
    } else {
        if (is_paused() || is_slow())
            remaining = point->remaining - get_speed();
        else
            remaining = point->remaining -= get_speed();
    }
    amount = remaining / (trail->lifetime * get_speed());
    scale[0] = scale[1] = state->fade * (trail->scale_end + amount * (trail->scale_start - trail->scale_end));
    payload.v[3] = color->v[3] =
        state->fade * (trail->alpha_end + amount * (trail->alpha_start - trail->alpha_end));
    if (trail->pull) {
        subtract(point, state->eye, &offset);
        scale_normalize_xyz_copy_and_return_length(trail->pull, &offset, &offset);
        add(&offset, point, &position);
    }
    func_00136BE0(&position, scale, &payload);
}
