#include "m2c_prelude.h"

extern void *g_render_data_base;

s32 func_001D08F0(void) {
    M2C_FIELD(g_render_data_base, s32 *, 0x8954) = 0;
    return 1;
}
