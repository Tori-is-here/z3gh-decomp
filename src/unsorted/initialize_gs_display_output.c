#include "m2c_prelude.h"

M2C_UNK initialize_gs_output_configuration();
M2C_UNK sceGsSetHalfOffset_00101230();
M2C_UNK sceGsSwapDBuffDc_00101808();
M2C_UNK wait_or_read_vif1_gif_busy_flags();
M2C_UNK sceGsSyncV_00100DE0();
M2C_UNK set_centered_gs_xyoffset();
extern s32 D_0042802C;
extern s32 D_00428030;
extern s32 D_00428050;
extern s32 D_00428054;
extern s8 D_00428078;
extern M2C_UNK D_00436540[];
extern u64 D_12001000[];

void initialize_gs_display_output(void)
{
  s32 temp_s0;
  D_00428050 = 0x3F800000;
  D_00428054 = 0;
  initialize_gs_output_configuration();
  temp_s0 = ((s32) (&(*D_00436540))) | 0x20000000;
  D_0042802C = (s32) (((s64) (((((u64) (*D_12001000)) >> 0xD) & 1) << 0x20)) >> 0x20);
  D_00428030 = 0;
  if (D_00428078 != 0)
  {
    s16 field_offset = (s16)D_0042802C;
    sceGsSetHalfOffset_00101230(temp_s0 + 0x60, 0x800, 0x800, field_offset);
    field_offset = (s16)D_0042802C;
    set_centered_gs_xyoffset(temp_s0 + 0xE0, 0x800, 0x800, field_offset);
  }
  else
  {
    sceGsSetHalfOffset_00101230(temp_s0 + 0x60, 0x800, 0x800, 0);
    set_centered_gs_xyoffset(temp_s0 + 0xE0, 0x800, 0x800, 0);
  }
  sceGsSwapDBuffDc_00101808(temp_s0, D_0042802C ^ 1);
  sceGsSwapDBuffDc_00101808(temp_s0, D_0042802C);
  wait_or_read_vif1_gif_busy_flags(0, 0);
  sceGsSyncV_00100DE0(0);
}
