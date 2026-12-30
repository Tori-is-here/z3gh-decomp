#include "m2c_prelude.h"

extern s32 D_00428470;

void mask_and_set_render_feature_flags(s32 arg0, s32 arg1) {
    D_00428470 &= arg0;
    D_00428470 |= arg1;
}
