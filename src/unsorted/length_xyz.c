#include "m2c_prelude.h"

asm f32 length_xyz(const void *vector)
{
    lqc2 vf1, 0(a0)
    vmul.xyz vf1, vf1, vf1
    vaddy.x vf1, vf1, vf1y
    vaddz.x vf1, vf1, vf1z
    qmfc2 at, vf1
    mtc1 at, f0
    jr ra
    sqrt.s f0, f0
}
