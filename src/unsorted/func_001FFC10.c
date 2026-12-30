#include "m2c_prelude.h"
#include "vector_math.h"
#include "vu_inline.h"
typedef union {u128 align;f32 f[4];} CollisionVector;
typedef struct CollisionSphere {CollisionVector center;f32 radius;} CollisionSphere;
typedef struct CollisionSegment {CollisionVector start,end;f32 length,radius;} CollisionSegment;
extern s32 D_004D27E8[];
s32 func_001FFC10(f32 *position, f32 *normal, const CollisionSphere *sphere, const void *unused,
                 const CollisionSegment *segment)
{
    CollisionVector line;
    CollisionVector delta;
    CollisionVector projected;
    f32 scalar;
    f32 dist;
    s32 inbounds;
    if (D_004D27E8[0] == 0) {
        return 0;
    }
    {
        CollisionVector *out = &line;
        const CollisionVector *end = &segment->end;
        const CollisionVector *start = &segment->start;
        vu_subtract(out, (void *)end, (void *)start);
    }
    {
        CollisionVector *out = &delta;
        const CollisionVector *point = &sphere->center;
        const CollisionVector *start = &segment->start;
        vu_subtract(out, (void *)point, (void *)start);
    }
    dist = segment->length;
    scale_vector4(projected.f, line.f, dot_product_xyz(delta.f, line.f) / (dist * dist));
    {
        CollisionVector *out = &projected;
        const CollisionVector *start = &segment->start;
        vu_add(out, out, (void *)start);
    }
    if (!(distance_between_xyz_points(projected.f, sphere->center.f) <= sphere->radius + segment->radius)) {
        return 0;
    }
    inbounds = 0;
    if (segment->start.f[0] < segment->end.f[0]) {
        if (!(projected.f[0] < segment->start.f[0]) && projected.f[0] <= segment->end.f[0]) {
            ++inbounds;
        }
    } else {
        if (projected.f[0] <= segment->start.f[0] && !(projected.f[0] < segment->end.f[0])) {
            ++inbounds;
        }
    }
    if (segment->start.f[1] < segment->end.f[1]) {
        if (!(projected.f[1] < segment->start.f[1]) && projected.f[1] <= segment->end.f[1]) {
            ++inbounds;
        }
    } else {
        if (projected.f[1] <= segment->start.f[1] && !(projected.f[1] < segment->end.f[1])) {
            ++inbounds;
        }
    }
    if (segment->start.f[2] < segment->end.f[2]) {
        if (!(projected.f[2] < segment->start.f[2]) && projected.f[2] <= segment->end.f[2]) {
            ++inbounds;
        }
    } else {
        if (projected.f[2] <= segment->start.f[2] && !(projected.f[2] < segment->end.f[2])) {
            ++inbounds;
        }
    }
    if (inbounds < 3) {
        return 0;
    }
    {
        CollisionVector *out = &line;
        const CollisionVector *point = &sphere->center;
        vu_subtract(out, (void *)point, &projected);
    }
    normalize_vector3_in_place(line.f);
    scalar = segment->radius;
    vu_copy(normal, &line);
    scale_vector4(line.f, line.f, scalar);
    {
        void *vp_1 = &line;
        void *vp_2 = &projected;
        vu_add(position, vp_1, vp_2);
    }
    return 1;
}
