#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Sphere {
    f32 position[4];
    f32 radius;
    f32 contact_radius;
} Sphere;
extern s32 D_004D27E8[];
extern f32 squared_length_xyz(f32 *);
extern f32 normalize_vector3_in_place(f32 *);
extern void scale_vector4(f32 *, f32 *, f32);

s32 func_001FFE70(f32 *position, f32 *normal, Sphere *first, void *unused, Sphere *second)
{
    f32 difference[4];
    f32 distance;
    f32 limit;

    if (D_004D27E8[0] == 0)
        return 0;
    vu_subtract(difference, first->position, second->position);
    distance = squared_length_xyz(difference);
    limit = second->contact_radius;
    if (!(distance <= first->contact_radius + limit))
        return 0;
    normalize_vector3_in_place(difference);
    vu_copy(normal, difference);
    scale_vector4(difference, difference, second->radius);
    vu_add(position, difference, second->position);
    return 1;
}
