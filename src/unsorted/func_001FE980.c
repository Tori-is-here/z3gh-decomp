#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Triangle {
    Vector normal;
    s32 material;
    s32 corners[3];
} Triangle;

extern s32 D_004D27E8[];
extern f32 dot_product_xyz(const void *, const void *);
extern f32 length_xyz(const void *);
extern f32 normalize_vector3_in_place(void *);
extern void scale_vector4(f32, void *, const void *);

static inline void get_edge(void *second, void *first, void *out)
{
    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}

static inline void get_difference(void *out, void *first, void *second)
{
    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}

static inline void get_cross(void *out, void *second, void *first)
{
    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        vopmula.xyz ACC, vf1, vf2
        vopmsub.xyz vf1, vf2, vf1
        sqc2 vf1, 0(out)
    }
}

static inline Vector *get_corner(Vector **corners, s32 i)
{
    return corners[i];
}

static inline f32 get_sum(f32 a, f32 b)
{
    return a + b;
}

s32 func_001FE980(Vector *hit, Vector *normal, Vector *start, Vector *end, Vector *vertices,
                  Triangle *triangle)
{
    Vector *corners[3];
    Vector edges[3];
    Vector cross[3];
    Vector direction;
    Vector point;
    Vector second;
    Vector first;
    Vector face;
    f32 length, distance, slope, time, sum;
    s32 i;
    Vector *plane;

    if (D_004D27E8[0] == 0)
        return 0;
    vertices++;
    corners[0] = &vertices[triangle->corners[0]];
    corners[1] = &vertices[triangle->corners[1]];
    corners[2] = &vertices[triangle->corners[2]];
    distance = -(corners[0]->x * triangle->normal.x + corners[0]->y * triangle->normal.y +
                 corners[0]->z * triangle->normal.z);
    plane = &triangle->normal;
    get_difference(&direction, end, start);
    slope = dot_product_xyz(&direction, plane);
    if (slope < 0.001f && slope > -0.001f)
        return 0;
    length = length_xyz(&direction);
    normalize_vector3_in_place(&direction);
    time = -(dot_product_xyz(plane, start) + distance) / dot_product_xyz(plane, &direction);
    if (time > length || time < 0.0f)
        return 0;
    scale_vector4(time, &point, &direction);
    vu_add(&point, &point, start);
    get_edge(corners[0], get_corner(corners, 1), &first);
    get_difference(&second, get_corner(corners, 2), get_corner(corners, 1));
    get_cross(&face, &second, &first);
    for (i = 0; i < 3; i++)
        get_difference(&edges[i], corners[i], &point);
    get_cross(&cross[0], &edges[1], &edges[0]);
    get_cross(&cross[1], &edges[2], &edges[1]);
    get_cross(&cross[2], &edges[0], &edges[2]);
    slope = length_xyz(&face);
    sum = length_xyz(&cross[0]) + length_xyz(&cross[1]);
    if (get_sum(length_xyz(&cross[2]), sum) <= slope + 0.01f) {
        vu_copy(normal, plane);
        vu_copy(hit, &point);
        return 1;
    }
    return 0;
}
