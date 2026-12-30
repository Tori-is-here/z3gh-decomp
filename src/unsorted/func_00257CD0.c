#include "m2c_prelude.h"

extern u8 *g_render_data_base;
extern u8 *D_004D27C0[8];
extern s32 D_004D27E0[];

s32 func_00257CD0(void *arg0, s32 *arg1) {
    s32 var_a0;

    var_a0 = 0;
    if ((M2C_FIELD(D_004D27C0[0], s32 *, 4) == 2) && ((*D_004D27E0) == 0)) {
        var_a0 = 1;
    }
    if (M2C_FIELD(g_render_data_base, s16 *, 0x7EA) & 1) {
        var_a0 = 0;
    }
    *arg1 = var_a0;
    return 1;
}
