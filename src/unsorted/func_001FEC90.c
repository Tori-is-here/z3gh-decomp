#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Cone {
    Vector base;
    Vector apex;
    f32 height, radius;
} Cone;

extern s32 D_004D27E8[];
extern f32 length_xyz(const void *);
extern f32 normalize_vector3_in_place(void *);
extern void scale_vector4(f32, void *, const void *);
extern void func_00134AA0(s32, s32, void *, s32);
extern void func_00136DC0(void *, void *);
extern void flush_render_packet_batch(void);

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

s32 func_001FEC90(Vector *hit, Vector *normal, Vector *start, Vector *end, Cone *cone)
{
    Vector direction, outward, color, target;
    f32 low, high;
    f32 length, time;
    f32 x, y, z, slope;
    f32 a, b, c, discriminant, sign, root, first, second, first_size, second_size;
    s32 found;

    if (D_004D27E8[0] == 0)
        return 0;
    low = end->y;
    if (!(start->y <= low)) {
        high = start->y;
    } else {
        high = low;
        low = start->y;
    }
    if (high < cone->base.y || low > cone->base.y + cone->height)
        return 0;
    slope = cone->radius / cone->height;
    slope = slope * slope;
    vu_subtract(&direction, end, start);
    length = length_xyz(&direction);
    normalize_vector3_in_place(&direction);
    x = start->x - cone->apex.x;
    z = start->z - cone->apex.z;
    y = start->y;
    a = direction.x * direction.x + direction.z * direction.z + slope * (direction.y * direction.y);
    b = 2.0f * (direction.x * x + direction.z * z + slope * (direction.y * y));
    c = x * x + z * z + slope * (y * y - cone->apex.y * cone->apex.y);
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
        scale_vector4(time, hit, &direction);
        vu_add(hit, hit, start);
        vu_copy(&outward, &cone->base);
        outward.y = hit->y;
        vu_subtract(&outward, hit, &outward);
        normalize_vector3_in_place(&outward);
        vu_copy(normal, &outward);
        color.x = 1.0f;
        color.y = 1.0f;
        color.z = 0.0f;
        color.w = 1.0f;
        scale_vector4(100.0f, &target, normal);
        vu_add(&target, &target, hit);
        func_00134AA0(1, 0x100, &color, 0);
        func_00136DC0(hit, &target);
        flush_render_packet_batch();
        color.x = 1.0f;
        color.y = 1.0f;
        color.z = 0.0f;
        color.w = 1.0f;
        vu_copy(&target, hit);
        target.y += 100.0f;
        func_00134AA0(1, 0x100, &color, 0);
        func_00136DC0(hit, &target);
        flush_render_packet_batch();
        func_00134AA0(1, 0x100, &color, 0);
        func_00136DC0(hit, start);
        flush_render_packet_batch();
        return 1;
    }
    return 0;
}
