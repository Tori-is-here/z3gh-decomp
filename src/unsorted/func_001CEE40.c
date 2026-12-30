#include "m2c_prelude.h"

extern void *g_render_data_base;

s32 func_001CEE40(void *arg0, void *arg1) {
    M2C_FIELD(arg1, f32 *, 0x40) = (f32) M2C_FIELD(g_render_data_base, f32 *, 0x89A0);
    return 1;
}
