#include "m2c_prelude.h"

extern u8 *g_render_data_base;

void apply_masked_character_render_slot_byte_updates(s32 *arg0)
{
    s8 *var_a3;
    u8 *var_t1;
    s32 var_t0;
    var_a3 = g_render_data_base + 0x830;
    var_t1 = var_a3;
    var_t0 = 0;
    if (0 < *((s32 *)(((s8 *)g_render_data_base) + 0x8918))) {
        var_a3 = (s8 *)arg0;
        do {
            if (*arg0 & 1 << var_t0) {
                *((s8 *)(((s8 *)var_t1) + 0x1FF8)) = (s8)(*((s16 *)(((s8 *)var_a3) + 8)));
            }
            var_t0 += 1;
            var_a3 += 2;
            var_t1 += 0x2030;
        } while (var_t0 < *((s32 *)(((s8 *)g_render_data_base) + 0x8918)));
    }
}
