#include "m2c_prelude.h"

extern s32 D_00427ED4;

void set_render_control_flag_0x80(s32 arg0) {
    if (arg0 == 0) {
        D_00427ED4 = 0;
        return;
    }
    D_00427ED4 = 0x80;
}
