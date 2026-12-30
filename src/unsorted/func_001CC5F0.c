#include "m2c_prelude.h"

M2C_UNK test_character_animation_event_condition();
extern u8 *g_render_data_base;
extern s32 D_00428168;
extern s32 D_0042816C;

s32 func_001CC5F0(u8 *arg0) {
    switch (D_00428168) {                           /* irregular */
    case 0:
        return 3;
    case 1:
        M2C_FIELD(arg0, s32 *, 0x10) = 0;
        test_character_animation_event_condition(M2C_FIELD(g_render_data_base, s32 *, 0x8974), D_0042816C, 0);
        return 1;
    default:
        return 6;
    }
}
