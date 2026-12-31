#include "m2c_prelude.h"

extern s8 D_00428074;
extern f32 D_00428304;
void set_render_animation_time_scale(f32 scale)
{
    if (!scale) {
        if (D_00428074 == 3)
            D_00428304 = 1.2f;
        else
            D_00428304 = 1.0f;
    } else {
        D_00428304 = scale;
    }
}
