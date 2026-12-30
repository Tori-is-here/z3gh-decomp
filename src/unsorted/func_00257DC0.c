#include "m2c_prelude.h"

M2C_UNK func_0020BB50();
M2C_UNK cleanup_callback_record_registry();
M2C_UNK dispatch_scene_effect_callback_for_current_row();
M2C_UNK initialize_scene_effect_callback_records_for_current_row();
M2C_UNK prepare_dual_context_records();
extern u8 *D_004D27C0[];
extern s32 D_004D27E0[];

s32 func_00257DC0(void)
{
  if ((*((s32 *) (D_004D27C0[0] + 4))) > (2 - 1))
  {
    dispatch_scene_effect_callback_for_current_row();
    cleanup_callback_record_registry();
    func_0020BB50(0x02000000, 1);
    *D_004D27E0 ^= 1;
    prepare_dual_context_records(1);
    initialize_scene_effect_callback_records_for_current_row();
  }
  return 1;
}
