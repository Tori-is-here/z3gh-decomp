#include "m2c_prelude.h"
extern f32 atan2f(f32, f32);
extern void normalize_motion_quaternion(f32 *, f32 *);
static inline f32 square_root(f32 value)
{
    f32 result;

    asm volatile { sqrt.s result, value }
    return result;
}
static inline f32 positive_root(f32 value)
{
    if (value > 0.0f)
        return square_root(value);
    return 0.0f;
}
void motion_quaternion_to_euler_angles(f32 *x_angle, f32 *y_angle, f32 *z_angle, f32 *rotation)
{
    f32 q[4];
    f32 xx, xy, xz, xw, yy, yz, yw, zz, zw;
    f32 square, cosine_y;
    f32 length, sine, cosine;
    f32 m00, m01, m02, m10, m12, m11, m21;

    normalize_motion_quaternion(q, rotation);
    xx = q[0] * q[0];
    xy = q[0] * q[1];
    xz = q[0] * q[2];
    xw = q[0] * q[3];
    yy = q[1] * q[1];
    yz = q[1] * q[2];
    yw = q[1] * q[3];
    zz = q[2] * q[2];
    zw = q[2] * q[3];
    m00 = 1.0f - 2.0f * (yy + zz);
    m01 = 2.0f * (xy + zw);
    m02 = 2.0f * (xz - yw);
    square = 1.0f - m02 * m02;
    *y_angle = atan2f(-m02, positive_root(square));
    length = square_root(m00 * m00 + m01 * m01);
    if (length == 0.0f) {
        sine = 0.0f;
        cosine = 1.0f;
    } else {
        sine = m01 / length;
        cosine = m00 / length;
    }
    m10 = 2.0f * (xy - zw);
    m12 = 2.0f * (xz + yw);
    m11 = 1.0f - 2.0f * (xx + zz);
    m21 = 2.0f * (yz - xw);
    *x_angle = atan2f(m12 * sine - m21 * cosine, m11 * cosine - m10 * sine);
    *z_angle = atan2f(sine, cosine);
}
