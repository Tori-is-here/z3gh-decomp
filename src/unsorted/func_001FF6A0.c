#include "m2c_prelude.h"

#include "vu_inline.h"

typedef struct Vector {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vector;

typedef struct Sphere {
    Vector center;
    f32 radius;
    f32 radius_squared;
} Sphere;

typedef struct Triangle {
    Vector normal;
    s32 material;
    s32 corners[3];
} Triangle;

typedef struct VertexBlock {
    u8 unknown_00[0x10];
    Vector items[1];
} VertexBlock;

extern s32 D_004D27E8[];
extern f32 squared_length_xyz(const void *);
extern f32 length_xyz(const void *);
extern void scale_vector4(f32, void *, const void *);

static inline void get_sum(void *out, void *first, void *second)
{
    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        vadd.xyz vf1, vf1, vf2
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

static inline void get_cross(void *out, void *first, void *second)
{
    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        vopmula.xyz ACC, vf1, vf2
        vopmsub.xyz vf1, vf2, vf1
        sqc2 vf1, 0(out)
    }
}

static inline void vu_interpolate(void *out, void *first, void *second, f32 rate)
{
    s32 bits;
    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        mfc1 bits, rate
        nop
        qmtc2 bits, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz ACC, vf1, vf0x
        vmaddx.xyz vf1, vf2, vf3x
        sqc2 vf1, 0(out)
    }
}

static inline f32 get_absolute(f32 value)
{
    asm volatile { abs.s value, value }
    return value;
}

static inline f32 get_dot(Vector *a, Vector *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline s32 is_outside(f32 limit, f32 value)
{
    return !(limit > value);
}

static inline void get_edge(void *out, void *second, void *first)
{
    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}

static inline void get_turned(void *out, void *second, void *first)
{
    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        vopmula.xyz ACC, vf1, vf2
        vopmsub.xyz vf1, vf2, vf1
        sqc2 vf1, 0(out)
    }
}

static inline void get_sum2(void *out, void *second, void *first)
{
    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}

/* Tests a sphere against a triangle. Returns 1 when it touches the face and 2 when it touches an edge. */
s32 func_001FF6A0(Vector *hit, Vector *normal, Sphere *sphere, VertexBlock *block, Triangle *triangle)
{
    Vector offsets[3];
    f32 total;
    f32 distance;
    f32 perimeter;
    Vector cross[3];
    Vector point;
    Vector edges[3];
    f32 area;
    Vector *vertices;
    Vector *corners[3];
    Vector *plane;
    Vector face;

    if (D_004D27E8[0] == 0)
        return 0;
    plane = (Vector *)(void *)triangle;
    vertices = block->items;
    corners[0] = &vertices[triangle->corners[0]];
    corners[1] = &vertices[triangle->corners[1]];
    corners[2] = &vertices[triangle->corners[2]];
    distance = -get_dot(corners[0], &triangle->normal);
    distance += (sphere->center.z * triangle->normal.z +
                 (sphere->center.x * triangle->normal.x + sphere->center.y * triangle->normal.y));
    distance /= length_xyz(&triangle->normal);
    if (get_absolute(distance) > sphere->radius)
        return 0;
    vu_copy(&point, plane);
    scale_vector4(-distance, &point, &point);
    get_sum(&point, &point, &sphere->center);
    get_edge(&edges[0], corners[0], corners[1]);
    get_difference(&edges[1], corners[2], corners[1]);
    get_difference(&edges[2], corners[0], corners[2]);
    get_cross(&face, &edges[0], &edges[1]);
    {
        s32 i;
        for (i = 0; i < 3; i++)
            get_difference(&offsets[i], corners[i], &point);
    }
    get_turned(&cross[0], &offsets[1], &offsets[0]);
    get_cross(&cross[1], &offsets[1], &offsets[2]);
    get_turned(&cross[2], &offsets[0], &offsets[2]);
    area = length_xyz(&face);
    total = length_xyz(&cross[0]);
    total += length_xyz(&cross[1]);
    total = length_xyz(&cross[2]) + total;
    perimeter = length_xyz(&edges[0]) + length_xyz(&edges[1]) + length_xyz(&edges[2]);
    if (total <= 0.01f + (area + 2.0f * sphere->radius * perimeter +
                          area * area / (perimeter * perimeter * sphere->radius_squared))) {
        if (total <= 0.01f + area) {
            vu_copy(normal, plane);
            vu_copy(hit, &point);
            return 1;
        }
        {
            s32 i;
            for (i = 0; i < 3; i++) {
                Vector nearest;
                Vector ends[2];
                Vector **corner = &corners[i];
                vu_copy(&ends[0], *corner);
                get_sum2(&ends[1], &edges[i], *corner);
                {
                    f32 range = ends[0].y - ends[1].y;
                    f32 part = sphere->center.y - ends[1].y;
                    vu_interpolate(&nearest, &ends[1], &ends[0], part / range);
                }
                vu_copy(hit, &nearest);
                get_difference(normal, &sphere->center, &nearest);
                if (!is_outside(sphere->radius_squared, squared_length_xyz(normal)))
                    return 2;
            }
        }
    }
    return 0;
}
