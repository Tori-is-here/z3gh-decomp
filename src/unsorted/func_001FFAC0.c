#include "m2c_prelude.h"

#include "vector_math.h"
#include "vu_inline.h"

extern s32 D_004D27E8[];

s32 func_001FFAC0(f32 *out, f32 *normal, const f32 *point, const f32 *unused_motion, const f32 *shape)
{
    f32 vec[4];
    f32 height;
    f32 radius;
    if (!D_004D27E8[0]) {
        return 0;
    }
    if (!(point[1] <= shape[5]) || point[1] < shape[1]) {
        return 0;
    }
    vec[0] = point[0] - shape[4];
    vec[1] = 0.0f;
    vec[2] = point[2] - shape[6];
    vec[3] = 1.0f;
    height = shape[5] - point[1];
    radius = shape[9] * height / shape[8];
    if (!(length_xyz(vec) <= radius + point[4])) {
        return 0;
    }
    normalize_vector3_in_place(vec);
    vu_copy(normal, vec);
    scale_vector4(vec, vec, radius);
    vu_add(out, vec, (void *)shape);
    out[1] = shape[8] - height;
    return 1;
}
