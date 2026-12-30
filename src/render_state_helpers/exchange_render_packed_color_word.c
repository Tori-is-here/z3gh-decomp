#include "m2c_prelude.h"

extern s32 D_00427EE4;

s32 exchange_render_packed_color_word(s32 arg0) {
    s32 temp_v0;

    temp_v0 = D_00427EE4;
    D_00427EE4 = arg0;
    return temp_v0;
}
