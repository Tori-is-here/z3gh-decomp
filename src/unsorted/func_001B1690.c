#include "m2c_prelude.h"

s32 queue_file_read_by_id();
extern void *g_render_data_base;

s32 func_001B1690(void *arg0) {
    s32 temp_a0;
    s32 var_v0;
    void *temp_s0;

    temp_a0 = M2C_FIELD(arg0, s32 *, 0x160);
    temp_s0 = g_render_data_base;
    var_v0 = 0;
    if (temp_a0 != -1) {
        var_v0 = queue_file_read_by_id(temp_a0, 0, 1);
        M2C_FIELD(temp_s0, s32 *, 0x8AE4) = var_v0;
    }
    return var_v0;
}
