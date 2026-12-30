#include "m2c_prelude.h"

M2C_UNK func_001F89A0();
M2C_UNK background_noop_hook_001F9D80();
u8 * get_context_record_by_index();
s32 get_resource_header_entry();
M2C_UNK register_bg_callback_records_for_later_context_range();
M2C_UNK register_dynamic_callback_records_for_active_context();
M2C_UNK register_global_callback_record_for_context_index();
M2C_UNK register_ground_callback_records_for_active_context();
M2C_UNK register_lens_flare_callback_record();
M2C_UNK register_static_callback_records_for_active_context_range();
extern s32 D_004D27CC[];
extern s32 D_004D27E0[];

void func_0024C9D0(void)
{
    s32 new_var;
    s32 temp_s0;
    u8 *temp_a1;
    u8 *temp_s0_2;
    register_ground_callback_records_for_active_context();
    register_static_callback_records_for_active_context_range();
    register_bg_callback_records_for_later_context_range();
    register_dynamic_callback_records_for_active_context();
    background_noop_hook_001F9D80();
    register_lens_flare_callback_record();
    temp_s0 = *D_004D27CC;
    if (*D_004D27E0 == 0) {
        temp_s0_2 = get_context_record_by_index(3, 1);
        new_var = get_resource_header_entry(temp_s0, 0x27F);
        temp_a1 = *((u8 **)(temp_s0_2 + 0x10));
        *((s32 *)temp_a1) = new_var;
        *((s16 *)(*((u8 **)(temp_s0_2 + 0x10)) + 0xE)) = 1;
        func_001F89A0(temp_s0_2, temp_a1);
        register_global_callback_record_for_context_index(0);
    }
}
