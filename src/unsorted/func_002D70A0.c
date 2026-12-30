#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of func_002D70A0 (.L002CED50). */

M2C_UNK func_001F8960();
M2C_UNK func_001F89A0();
M2C_UNK func_002D6EA0();
M2C_UNK background_noop_hook_001F9D80();
void * get_context_record_by_index();
s32 get_resource_header_entry();
M2C_UNK register_bg_callback_records_for_later_context_range();
M2C_UNK register_dynamic_callback_records_for_active_context();
M2C_UNK register_global_callback_record_for_context_index();
M2C_UNK register_ground_callback_records_for_active_context();
M2C_UNK register_lens_flare_callback_record();
M2C_UNK register_static_callback_records_for_active_context_range();
M2C_UNK unregister_callback_record_by_word_10();
extern s32 D_004D27CC[];
extern s32 D_004D27E0[];

void func_002D70A0(void)
{
  s32 temp_s0;
  s8 *new_var;
  void *temp_v0;
  s32 new_var2;
  s32 new_var4;
  int new_var3;
  register_ground_callback_records_for_active_context();
  register_static_callback_records_for_active_context_range();
  register_bg_callback_records_for_later_context_range();
  register_dynamic_callback_records_for_active_context();
  background_noop_hook_001F9D80();
  register_lens_flare_callback_record();
  temp_s0 = *D_004D27CC;
  new_var2 = *D_004D27E0;
  switch (new_var2)
  {
    case 0:
      unregister_callback_record_by_word_10(get_context_record_by_index(4, 3));
      func_001F8960(*((s32 *) (((s8 *) get_context_record_by_index(3, 2)) + 4)), 0);
      func_001F8960(*((s32 *) (((s8 *) get_context_record_by_index(1, 0)) + 4)), 0);
      return;

    case 1:
      temp_v0 = get_context_record_by_index(3, 1);
      new_var = (s8 *) temp_v0;
      *((s16 *) (((s8 *) (*((s32 **) (new_var + 0x10)))) + 0xE)) = 1;
      *(*((s32 **) (new_var + 0x10))) = get_resource_header_entry(temp_s0, 0x27E);
      func_001F89A0(temp_v0);
      func_002D6EA0();
      register_global_callback_record_for_context_index(2);

  }

  return;
}
