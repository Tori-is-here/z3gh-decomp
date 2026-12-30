#include "m2c_prelude.h"

M2C_UNK func_001F3620();
M2C_UNK func_00283B30();
M2C_UNK func_00285680();
M2C_UNK func_0028D360();
M2C_UNK append_render_queue_record();
M2C_UNK begin_fade_increment_and_set_ready();
extern f32 D_0042803C;

void func_00284AF0(u8 *arg0)
{
    s8 temp_v1_2;
    u8 *new_var2;
    u8 *temp_a0;
    s8 *new_var;
    u8 *temp_s0;
    u8 *temp_v1;
    new_var2 = arg0 + 0x30;
    temp_s0 = *((u8 **)(arg0 + 0x38));
    func_00283B30(temp_s0);
    new_var = (s8 *)temp_s0;
    temp_v1 = *((u8 **)(new_var + 0x38));
    *((f32 *)(((s8 *)temp_v1) + 0x5C)) = *((f32 *)(((s8 *)temp_v1) + 0x5C)) + 0.05f * D_0042803C;
    append_render_queue_record(*((u8 **)(new_var + 0x38)));
    temp_a0 = *((u8 **)(new_var + 0x38));
    if (!(*((f32 *)(temp_a0 + 0x5C)) < 1.0f)) {
        if (*((s32 *)(new_var + 8)) != 0) {
            func_0028D360(temp_a0);
            *((s32 *)(new_var + 8)) = 0;
        }
        func_00285680();
        temp_v1_2 = *(new_var2 + 4);
        if (temp_v1_2 == 0) {
            func_001F3620(0xF, 0);
        } else {
            if (temp_v1_2 == 1) {
                func_001F3620(0x14, 0);
            }
        }
        begin_fade_increment_and_set_ready(0xA, 0);
    }
}
