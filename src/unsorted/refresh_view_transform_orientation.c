#include <math.h>
#include "view_transform_state.h"

extern float atan2f(float, float);
extern void motion_float_angles_to_quaternion(float *, float, float, float);

void refresh_view_transform_orientation(ViewTransformRecord *view)
{
    float delta[4];
    float *dst = delta;
    const float *operand = view->vector_operand_10;
    const float *source = view->source_vector;
    float xx, zz, horizontal, pitch, yaw;

    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(operand)
        lqc2 vf2, 0(source)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
    xx = delta[0] * delta[0];
    zz = delta[2] * delta[2];
    horizontal = sqrtf(xx + zz);
    pitch = atan2f(delta[1], horizontal);
    yaw = atan2f(-delta[0], -delta[2]);
    motion_float_angles_to_quaternion(view->orientation, pitch, yaw, 0.0f);
    view->flags &= ~1u;
}
