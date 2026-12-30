#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of func_0024BF70 (.L002479A0). */

M2C_UNK func_001F8960();
M2C_UNK func_0024BE90();
M2C_UNK func_002D5FD0();
M2C_UNK background_noop_hook_001F9D80();
u8 * get_context_record_by_index();
M2C_UNK register_bg_callback_records_for_later_context_range();
M2C_UNK register_dynamic_callback_records_for_active_context();
M2C_UNK register_global_callback_record();
M2C_UNK register_static_callback_records_for_active_context_range();
M2C_UNK register_lens_flare_callback_record();
M2C_UNK register_ground_callback_records_for_active_context();
extern s32 D_004D27E0[];

void func_0024BF70(void)
{
    u8 *temp_v0;
    register_ground_callback_records_for_active_context();
    register_static_callback_records_for_active_context_range();
    register_bg_callback_records_for_later_context_range();
    register_dynamic_callback_records_for_active_context();
    background_noop_hook_001F9D80();
    switch (*D_004D27E0) {
    case 0:
        register_lens_flare_callback_record();
        temp_v0 = get_context_record_by_index(0, 0);
        func_001F8960(*((s32 *)(temp_v0 + 4)), 0);
        register_global_callback_record(temp_v0);
        func_0024BE90();
        return;

    case 1:
        func_002D5FD0();
    }
}
