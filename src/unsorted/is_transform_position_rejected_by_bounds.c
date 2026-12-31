#include "m2c_prelude.h"

typedef struct Bounds {
    u8 unknown_00[0x20];
    f32 near_depth, far_depth;
    u8 unknown_28[8];
    f32 x_scale, y_scale, z_scale;
} Bounds;

typedef struct Position {
    f32 x, y, z, w;
} Position;

static inline f32 absolute(f32 x)
{
    f32 result;
    asm volatile { abs.s result, x }
    return result;
}

extern Bounds D_004346C0[];

s32 is_transform_position_rejected_by_bounds(Bounds *bounds, Position *position, f32 radius)
{
    f32 x;
    f32 near_depth;
    f32 depth;
    f32 far_depth;
    f32 y;
    f32 margin;
    f32 limit;
    s32 rejected;

    x = position->x;
    y = position->y;
    depth = position->z;
    rejected = 1;
    if (bounds == NULL) {
        bounds = D_004346C0;
    }
    x *= bounds->x_scale;
    y *= bounds->y_scale;
    margin = radius * bounds->z_scale;
    depth += margin;
    limit = absolute(depth);
    if (!(absolute(x) <= limit && absolute(y) <= limit)) {
        return rejected;
    }
    near_depth = bounds->near_depth + margin - radius;
    far_depth = radius + (bounds->far_depth + margin);
    depth *= far_depth + near_depth;
    depth -= 2.0f * far_depth * near_depth;
    depth /= far_depth - near_depth;
    if (!(absolute(depth) <= limit)) {
        return rejected;
    }
    rejected = 0;
    return rejected;
}
