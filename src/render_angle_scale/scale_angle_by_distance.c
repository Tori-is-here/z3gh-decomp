#include "m2c_prelude.h"

f32 distance_between_xyz_points(const f32 *, const f32 *);
f32 sinf(f32 x);

f32 scale_angle_by_distance(const f32 *point, const f32 *origin, f32 fparg0)
{
    f32 dist;
    f32 ang;
    f32 t;
    f32 result;
    dist = distance_between_xyz_points(point, origin);
    ang = 360.0f * fparg0 / 6.2831855f / 45.0f;
    if (dist <= 10.0f) {
        result = 0.015f * ang;
    } else {
        if (!(dist < 180.0f)) {
            result = 0.35f * ang;
        } else {
            t = sinf(1.5707964f * ((dist - 10.0f) / 170.0f));
            result = (0.015f * (1.0f - t) + 0.35f * t) * ang;
        }
    }
    return result;
}
