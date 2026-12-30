#include "m2c_prelude.h"

extern s8 D_00427970;
extern M2C_UNK D_00436540[];

void set_gs_display_output_option(s32 arg0)
{
  s32 temp_a1;
  D_00427970 = arg0;
  temp_a1 = ((s32) (&(*D_00436540))) | 0x20000000;
  if (arg0 != 0)
  {
    *((s64 *) (((s8 *) temp_a1) + 0x1A8)) = 5;
    *((s64 *) (((s8 *) temp_a1) + 0x318)) = 5;
  }
  else
  {
    *((s64 *) (((s8 *) temp_a1) + 0x1A8)) = 0xD;
    *((s64 *) (((s8 *) temp_a1) + 0x318)) = 0xD;
  }
}
