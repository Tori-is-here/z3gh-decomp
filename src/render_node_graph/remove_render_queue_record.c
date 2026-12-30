#include "m2c_prelude.h"

M2C_UNK memcpy_001256A0();
extern s32 D_004282B0;
extern u8 *D_004282B4;

void remove_render_queue_record(unsigned long arg0)
{
  u8 *var_a2;
  s32 var_a3;
  var_a3 = 0;
  if (0 < D_004282B0)
  {
    var_a2 = D_004282B4;
    loop_2:
    if (*(s32 *)var_a2 == arg0)
    {
      memcpy_001256A0(D_004282B4 + (var_a3 * 8), D_004282B4 + ((var_a3 + 1) * 8), (D_004282B0 - var_a3) * 8, var_a3);
      D_004282B0 -= 1;
      return;
    }

    var_a3 += 1;
    var_a2 += 8;
    if (var_a3 >= D_004282B0)
    {
    }
    else
    {
      goto loop_2;
    }
  }
}
