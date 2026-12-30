#include "m2c_prelude.h"

extern s32 D_00428470;

s32 is_render_feature_bit_0_set(void) {
    return (D_00428470 & 1) != 0;
}
