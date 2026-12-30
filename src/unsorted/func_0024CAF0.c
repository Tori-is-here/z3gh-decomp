#include "m2c_prelude.h"

M2C_UNK func_001F8960();
M2C_UNK func_0024C670();
M2C_UNK func_002D5FD0();
M2C_UNK background_noop_hook_001F9D80();
u8 * get_context_record_by_index();
M2C_UNK register_bg_callback_records_for_later_context_range();
M2C_UNK register_dynamic_callback_records_for_active_context();
M2C_UNK register_ground_callback_records_for_active_context();
M2C_UNK register_lens_flare_callback_record();
M2C_UNK register_static_callback_records_for_active_context_range();
M2C_UNK unregister_callback_record_by_word_10();
extern s32 g_script_vm_action_word_00428328;
extern s32 D_004D27E0[];

void func_0024CAF0(void)
{
    register_ground_callback_records_for_active_context();
    register_static_callback_records_for_active_context_range();
    register_bg_callback_records_for_later_context_range();
    register_dynamic_callback_records_for_active_context();
    background_noop_hook_001F9D80();
    register_lens_flare_callback_record();
    switch (*D_004D27E0) {
    case 0:
        g_script_vm_action_word_00428328 = 0;
        unregister_callback_record_by_word_10(get_context_record_by_index(4, 3));
        func_001F8960(*((s32 *)(get_context_record_by_index(1, 0) + 4)), 0);
        func_001F8960(*((s32 *)(get_context_record_by_index(3, 2) + 4)), 0);
        g_script_vm_action_word_00428328 = 0;
        func_0024C670();
        return;

    case 1:
        func_002D5FD0();
    }
}
