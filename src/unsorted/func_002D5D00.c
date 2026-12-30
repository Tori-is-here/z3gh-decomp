#include "m2c_prelude.h"

M2C_UNK func_002D5FD0();
M2C_UNK background_noop_hook_001F9D80();
M2C_UNK register_bg_callback_records_for_later_context_range();
M2C_UNK register_dynamic_callback_records_for_active_context();
M2C_UNK register_global_callback_record_for_context_index();
M2C_UNK register_ground_callback_records_for_active_context();
M2C_UNK register_static_callback_records_for_active_context_range();
extern s32 D_004D27E0[];

void func_002D5D00(void)
{
    register_ground_callback_records_for_active_context();
    register_static_callback_records_for_active_context_range();
    register_bg_callback_records_for_later_context_range();
    register_dynamic_callback_records_for_active_context();
    background_noop_hook_001F9D80();
    switch (*D_004D27E0) {
        return;
    case 0:
        register_global_callback_record_for_context_index(0);
        return;

    case 1:
        func_002D5FD0();
    }
}
