#include "m2c_prelude.h"

extern void *g_render_data_base;

void clear_bg_cross_fade_state_byte(void) {
    M2C_FIELD(g_render_data_base, s8 *, 0x89B5) = 0;
}
