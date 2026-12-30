#include "m2c_prelude.h"

M2C_UNK func_001F8960();
M2C_UNK func_002D5FD0();
M2C_UNK background_noop_hook_001F9D80();
u8 * get_context_record_by_index();
M2C_UNK register_bg_callback_records_for_later_context_range();
M2C_UNK register_dynamic_callback_records_for_active_context();
M2C_UNK register_global_callback_record_for_context_index();
M2C_UNK register_ground_callback_records_for_active_context();
M2C_UNK register_static_callback_records_for_active_context_range();
void unregister_callback_record_for_context_index(u32 active_context_selector, u32 record_index);
extern s32 D_004D27E0[];

void func_002D7530(void)
{
  register_ground_callback_records_for_active_context();
  register_static_callback_records_for_active_context_range();
  register_bg_callback_records_for_later_context_range();
  register_dynamic_callback_records_for_active_context();
  background_noop_hook_001F9D80();
  switch (*D_004D27E0)
  {
    case 0:
      func_001F8960(*((s32 *) (((s8 *) get_context_record_by_index(3, 1)) + 4)), 0);
      unregister_callback_record_for_context_index(4, 3);
      register_global_callback_record_for_context_index(2);
      return;

    return;
    case 1:
      func_002D5FD0();

  }

}
