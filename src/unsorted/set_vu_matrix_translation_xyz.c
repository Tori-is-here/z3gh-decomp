#include "m2c_prelude.h"

asm void set_vu_matrix_translation_xyz(f32 x, f32 y, f32 z)
{
    mfc1 t2, f14
    mfc1 t1, f13
    mfc1 t0, f12
    qmtc2 t2, vf3
    qmtc2 t1, vf2
    qmtc2 t0, vf1
    vaddx.x vf31, vf0, vf1x
    vaddx.y vf31, vf0, vf2x
    vaddx.z vf31, vf0, vf3x
    jr ra
    vaddx.w vf31, vf0, vf0x
}
