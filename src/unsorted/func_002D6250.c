#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of func_002D6250 (.L002CDF58). */

M2C_UNK func_001F89A0();
M2C_UNK func_002D5FD0();
M2C_UNK func_002D6170();
M2C_UNK register_static_callback_records_for_active_context_range();
u8 * get_context_record_by_index();
M2C_UNK register_dynamic_callback_records_for_active_context();
M2C_UNK background_noop_hook_001F9D80();
M2C_UNK register_global_callback_record_for_context_index();
M2C_UNK register_bg_callback_records_for_later_context_range();
M2C_UNK register_ground_callback_records_for_active_context();
void unregister_callback_record_for_context_index(u32 active_context_selector, u32 record_index);
extern s32 D_004D27E0[];

typedef struct {
    s8 pad_0[0x10];
    u8 *unk_10;
} S_temp_v0_2;
typedef struct {
    s8 pad_0[0x10];
    u8 *unk_10;
} S_temp_v0;

void func_002D6250(void)
{
    S_temp_v0 *temp_v0;
    register_ground_callback_records_for_active_context();
    register_static_callback_records_for_active_context_range();
    register_bg_callback_records_for_later_context_range();
    register_dynamic_callback_records_for_active_context();
    background_noop_hook_001F9D80();
    switch (*D_004D27E0) {
    case 0:
        register_global_callback_record_for_context_index(0);
        unregister_callback_record_for_context_index(4, 2);
        temp_v0 = (S_temp_v0 *)get_context_record_by_index(3, 1);
        *((s16 *)(temp_v0->unk_10 + 0xE)) = 1;
        func_001F89A0(temp_v0);
        func_002D6170();
        break;

    case 1:
        func_002D5FD0();
        break;
    }
}
