#include "m2c_prelude.h"

M2C_UNK func_001305F0();
void configure_view_projection_state(void *, f32, f32);
M2C_UNK fill_default_view_projection_parameters();
M2C_UNK initialize_identity_matrix();
M2C_UNK memset_00125858();
M2C_UNK prepare_dual_context_records();
M2C_UNK queue_gs_scissor_rect();
M2C_UNK set_character_resource_file_mode();
M2C_UNK transform_four_vectors_with_two_global_matrices();
extern s8 D_00428074;
extern s32 D_004284B8;
extern f32 D_004284C0;
extern u8 D_00560150[];
extern u8 D_00570850[];
extern u8 D_00570B10[];
extern u8 D_00570C30[];
extern u8 D_005710B0[];
extern u8 D_005713F0[];
extern u8 D_005715F0[];

void func_002B7F30(s32 arg0)
{
  f32 var_f0;
  D_004284B8 = 0;
  memset_00125858(D_00560150 + (arg0 * 0x8380), 0, 0x8380);
  memset_00125858(D_005710B0 + (arg0 * 0x1A0), 0, 0x1A0);
  memset_00125858(D_00570850 + (arg0 * 0x160), 0, 0x160);
  memset_00125858(D_00570B10 + (arg0 * 0x90), 0, 0x90);
  memset_00125858(D_00570C30 + (arg0 * 0x240), 0, 0x240);
  memset_00125858(D_005713F0 + (arg0 * 0xA0), 0, 0xA0);
  initialize_identity_matrix(0);
  memset_00125858(D_005715F0, 0, 0x60);
  fill_default_view_projection_parameters(D_005715F0);
  configure_view_projection_state(D_005715F0, 0.0f, 0.0f);
  transform_four_vectors_with_two_global_matrices(0);
  queue_gs_scissor_rect(0, 0);
  if (D_00428074 != 3)
  {
    var_f0 = 1.0f;
  }
  else
  {
    var_f0 = 1.2f;
  }
  D_004284C0 = var_f0;
  func_001305F0();
  prepare_dual_context_records(2);
  set_character_resource_file_mode(0);
}
