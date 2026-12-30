#include "m2c_prelude.h"

extern s32 g_render_data_base;

s32 func_001CD1D0(void *arg0, void *arg1) {
    M2C_FIELD(arg1, f32 *, 0x40) = (f32) M2C_FIELD(((*M2C_FIELD(arg1, s32 **, 0x2C) << 5) + g_render_data_base), f32 *, 0x5C4);
    return 1;
}
