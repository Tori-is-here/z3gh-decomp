#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Sphere {
    f32 center[4];
    f32 radius;
    f32 squared_radius;
} Sphere;

extern s32 D_004D27E8[];
extern f32 dot_product_xyz(f32 *, f32 *);
extern f32 length_xyz(f32 *);
extern f32 normalize_vector3_in_place(f32 *);
extern f32 squared_length_xyz(f32 *);
extern void scale_vector4(f32, f32 *, f32 *);

static inline f32 absolute(f32 value)
{
    f32 result;

    asm volatile { abs.s result, value }
    return result;
}

static inline f32 square_root(f32 value)
{
    f32 result;

    asm volatile { sqrt.s result, value }
    return result;
}

static inline f32 get_sign(f32 value)
{
    return value < 0.0f ? -1.0f : 1.0f;
}

s32 func_001FF3F0(f32 *point, f32 *normal, f32 *start, f32 *end, Sphere *sphere)
{
    f32 direction[4];
    f32 offset[4];
    f32 length;
    f32 a;
    f32 b;
    f32 c;
    f32 discriminant;
    f32 q;
    f32 first;
    f32 second;
    f32 distance;
    f32 near;
    f32 far;
    s32 hit;

    if (D_004D27E8[0] == 0)
        return 0;
    vu_subtract(direction, end, start);
    length = length_xyz(direction);
    normalize_vector3_in_place(direction);
    vu_subtract(offset, start, sphere->center);
    a = direction[0] + direction[1] + direction[2];
    b = 2.0f * dot_product_xyz(direction, offset);
    c = squared_length_xyz(offset) - sphere->squared_radius;
    discriminant = b * b - 4.0f * a * c;
    if (discriminant < 0.0f)
        return 0;
    q = -(b + get_sign(b) * square_root(discriminant)) / 2.0f;
    first = q / a;
    second = c / q;
    distance = first;
    near = absolute(first);
    far = absolute(second);
    if (!(near <= far)) {
        distance = second;
        near = far;
        second = first;
    }
    hit = 0;
    if (get_sign(distance) == get_sign(second)) {
        if (near <= length)
            hit = 1;
    } else {
        hit = 1;
        if (!(distance < 0.0f))
            distance = second;
    }
    if (hit) {
        scale_vector4(distance, point, direction);
        vu_add(point, point, start);
        vu_subtract(normal, point, sphere->center);
        normalize_vector3_in_place(normal);
        return 1;
    }
    return 0;
}
