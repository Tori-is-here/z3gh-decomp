#include "m2c_prelude.h"

asm void scale_active_vu_matrix_xyz_from_scalars(f32 x, f32 y, f32 z)
{
    mfc1 t0, f12
    mfc1 t1, f13
    mfc1 t2, f14
    qmtc2 t0, vf1
    qmtc2 t1, vf2
    qmtc2 t2, vf3
    vaddx.y vf1, vf0, vf2x
    vaddx.z vf1, vf0, vf3x
    vmulx.xyz vf28, vf28, vf1x
    vmuly.xyz vf29, vf29, vf1y
    vmulz.xyz vf30, vf30, vf1z
    jr ra
    nop
}
