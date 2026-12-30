#include "m2c_prelude.h"

typedef union { s128 q; f32 f[4]; } Quad;
typedef struct Point Point;
struct Point {
    Quad position;
    u8 reserved[0x20];
    f32 remaining;
    Point *earlier;
};
typedef struct {
    u8 reserved[0x48];
    f32 scale_start;
    f32 scale_end;
    u8 between[4];
    f32 quad_start;
    f32 quad_end;
    s32 lifetime;
    u8 tail[0x1C];
    s32 subdivisions;
} TrailSettings;
typedef struct {
    const TrailSettings *trail;
    u8 reserved[0x28];
    f32 fade;
} TrailState;

extern u8 *D_00428160;
extern s8 D_00428074;
extern void func_00136BE0(const void *, const f32 *, const void *);

void func_002CE810(Point *point, const TrailState *state, Quad *quad, f32 *scale)
{
    Point *earlier = point->earlier;
    s32 i;
    Quad payload;
    Quad position;
    const TrailSettings *trail = state->trail;
    s32 subdivisions;
    f32 remaining;
    f32 rate;
    f32 amount;
    payload.f[0] = quad->f[0];
    payload.f[1] = quad->f[1];
    payload.f[2] = quad->f[2];
    subdivisions = trail->subdivisions;
    for (i = 0; i < subdivisions; subdivisions = trail->subdivisions, ++i) {
        f32 intervals = subdivisions + 1;
        f32 next_index = i + 1;
        f32 alpha = next_index / intervals;
        f32 interpolation_rate;
        f32 lifetime_rate;
        if (D_00428160) {
            interpolation_rate = *((f32 *)(D_00428160 + 0x8930));
        } else {
            interpolation_rate = (D_00428074 != 3) ? (1.0f) : (1.2f);
        }
        remaining = point->remaining + (-1.0f + alpha) * interpolation_rate;
        if (D_00428160) {
            lifetime_rate = *((f32 *)(D_00428160 + 0x8930));
        } else {
            lifetime_rate = (D_00428074 != 3) ? (1.0f) : (1.2f);
        }
        amount = remaining / (trail->lifetime * lifetime_rate);
        scale[0] =
            (scale[1] = state->fade * (trail->scale_end + amount * (trail->scale_start - trail->scale_end)));
        payload.f[3] =
            (quad->f[3] = state->fade * (trail->quad_end + amount * (trail->quad_start - trail->quad_end)));
        position.f[0] = point->position.f[0] - alpha * (point->position.f[0] - earlier->position.f[0]);
        position.f[1] = point->position.f[1] - alpha * (point->position.f[1] - earlier->position.f[1]);
        position.f[2] = point->position.f[2] - alpha * (point->position.f[2] - earlier->position.f[2]);
        position.f[3] = 1.0f;
        func_00136BE0(&position, scale, &payload);
    }

    if (D_00428160) {
        rate = *((f32 *)(D_00428160 + 0x8930));
    } else {
        rate = (D_00428074 != 3) ? (1.0f) : (1.2f);
    }
    remaining = point->remaining;
    remaining -= rate;
    point->remaining = remaining;
    if (D_00428160) {
        rate = *((f32 *)(D_00428160 + 0x8930));
    } else {
        rate = (D_00428074 != 3) ? (1.0f) : (1.2f);
    }
    amount = remaining / (trail->lifetime * rate);
    scale[0] =
        (scale[1] = state->fade * (trail->scale_end + amount * (trail->scale_start - trail->scale_end)));
    payload.f[3] =
        (quad->f[3] = state->fade * (trail->quad_end + amount * (trail->quad_start - trail->quad_end)));
    func_00136BE0(&point->position, scale, &payload);
}
