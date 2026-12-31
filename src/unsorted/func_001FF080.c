#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Cylinder {
    Vector start;
    Vector end;
    f32 radius, height;
    f32 radius_squared;
} Cylinder;

extern s32 D_004D27E8[];
extern void build_half_angle_quaternion(void *, void *, void *);
extern void func_00142D30(void *, void *, void *, void *);
extern f32 length_xyz(const void *);
extern f32 normalize_vector3_in_place(void *);
extern void scale_vector4(f32, void *, const void *);

static inline f32 get_absolute(f32 value)
{
    asm volatile { abs.s value, value }
    return value;
}

static inline f32 get_root(f32 value)
{
    asm volatile { sqrt.s value, value }
    return value;
}

static inline f32 get_sign(f32 value)
{
    return value < 0.0f ? -1.0f : 1.0f;
}

static inline void get_difference(void *second, void *first, void *out)
{
    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}

s32 func_001FF080(Vector *hit, Vector *normal, Vector *start, Vector *end, Cylinder *cylinder)
{
    Vector axis, up, rotation, inverse, from, to, direction;
    f32 length, time;
    f32 x, z;
    f32 low, high;
    f32 a, b, c, discriminant, sign, root, first, second, first_size, second_size;
    s32 found;

    if (D_004D27E8[0] == 0)
        return 0;
    vu_subtract(&axis, &cylinder->end, &cylinder->start);
    vu_clear(&up);
    up.y = 100.0f;
    build_half_angle_quaternion(&rotation, &up, &axis);
    vu_negate(&inverse, &rotation);
    vu_subtract(&from, start, &cylinder->start);
    vu_subtract(&to, end, &cylinder->start);
    func_00142D30(&from, start, &inverse, &cylinder->start);
    func_00142D30(&to, end, &inverse, &cylinder->start);
    vu_copy(&from, start);
    vu_copy(&to, end);
    low = end->y;
    if (!(start->y <= low)) {
        high = start->y;
    } else {
        high = low;
        low = start->y;
    }
    if (high < cylinder->start.y || low > cylinder->end.y)
        return 0;
    from.y = 0.0f;
    to.y = 0.0f;
    get_difference(&from, &to, &direction);
    length = length_xyz(&direction);
    normalize_vector3_in_place(&direction);
    x = start->x - cylinder->start.x;
    z = start->z - cylinder->start.z;
    a = direction.x * direction.x + direction.z * direction.z;
    b = 2.0f * (direction.x * x + direction.z * z);
    c = x * x + z * z - cylinder->radius_squared;
    discriminant = b * b - 4.0f * a * c;
    if (discriminant < 0.0f)
        return 0;
    sign = get_sign(b);
    root = -(b + sign * get_root(discriminant)) / 2.0f;
    first = root / a;
    second = c / root;
    time = first;
    first_size = get_absolute(first);
    second_size = get_absolute(second);
    if (first_size > second_size) {
        time = second;
        first_size = second_size;
        second = first;
    }
    found = 0;
    if (get_sign(time) == get_sign(second)) {
        if (first_size <= length)
            found = 1;
    } else {
        found = 1;
        if (!(time < 0.0f))
            time = second;
    }
    if (found) {
        get_difference(start, end, &direction);
        scale_vector4(time / length, hit, &direction);
        vu_add(hit, hit, start);
        vu_subtract(normal, hit, &cylinder->start);
        normal->y = 0.0f;
        normalize_vector3_in_place(normal);
        return 1;
    }
    return 0;
}
