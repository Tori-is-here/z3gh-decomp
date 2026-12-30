#include "m2c_prelude.h"

extern u8 *g_render_data_base;

s32 func_001B2D20(void) {
    if (g_render_data_base == NULL) {
        return -2;
    }
    if (M2C_FIELD(g_render_data_base, s8 *, 0x8AEC) != 0) {
        return M2C_FIELD(g_render_data_base, s32 *, 0x8938);
    }
    return -1;
}
