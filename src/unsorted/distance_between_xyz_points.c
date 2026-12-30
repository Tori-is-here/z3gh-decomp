#include "m2c_prelude.h"

asm f32 distance_between_xyz_points(const void *a, const void *b)
{
    lqc2 vf1, 0(a0)
    lqc2 vf2, 0(a1)
    vsub.xyz vf1, vf1, vf2
    vmul.xyz vf1, vf1, vf1
    vaddy.x vf1, vf1, vf1y
    vaddz.x vf1, vf1, vf1z
    qmfc2 at, vf1
    mtc1 at, f0
    jr ra
    sqrt.s f0, f0
}
