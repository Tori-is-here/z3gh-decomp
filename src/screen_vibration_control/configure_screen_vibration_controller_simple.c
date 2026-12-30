#include "m2c_prelude.h"

M2C_UNK memset_00125858();
u8 *register_tcb();
extern s32 g_render_data_base;
extern M2C_UNK D_00428170;
extern s32 D_004208D0[];
extern void clear_screen_vibration_controller();
extern void update_screen_vibration_controller();

s32 configure_screen_vibration_controller_simple(u8 **arg0, u8 *arg1)
{
    s32 temp_s4;
    s32 temp_s3;
    s32 temp_s2;
    s32 temp_s1;
    u8 *temp_s0;
    s32 offset;
    s32 *params;
    u8 *controller;
    u8 *state;
    params = *((s32 **)(arg1 + 0x2C));
    temp_s4 = params[0];
    temp_s3 = params[1];
    temp_s2 = params[2];
    temp_s1 = params[3];
    offset = temp_s1 * 4;
    temp_s0 = *((u8 **)(((s8 *)(offset + g_render_data_base)) + 0x8974));
    if (*((s16 *)(temp_s0 + 0x13A4)) <= -1) {
        return 1;
    }
    controller = *((u8 **)(((u8 *)(&D_00428170)) + offset));
    if (controller == 0) {
        controller = register_tcb(&update_screen_vibration_controller, &clear_screen_vibration_controller,
                                  0x5380, *((s32 *)(*arg0 + 0x14)), *((s32 *)(*arg0 + 0x18)), D_004208D0);
        *((u8 **)(((u8 *)(&D_00428170)) + offset)) = controller;
    }
    state = controller + 0x30;
    memset_00125858(state, 0, 0x14);
    *((s32 *)state) = temp_s1;
    *((s32 *)(state + 4)) = *((s16 *)(temp_s0 + 0x13A4));
    *((s32 *)(state + 0xC)) = 0;
    *((f32 *)(state + 0x10)) = temp_s4;
    *(state + 8) = temp_s2;
    *(state + 9) = temp_s3;
    return 1;
}
