#include "m2c_prelude.h"

extern u8 *D_0042839C;

s32 func_00274200(void)
{
  s32 temp_a0;
  s32 var_t0;
  s32 var_a3;
  s32 var_a2;
  u8 *var_a1;
  u8 *p;
  s32 *q;
  var_t0 = 0;
  var_a3 = 0;
  p = D_0042839C;
  q = (s32 *)(p + 0x50);
  var_a2 = *q + 1;
  if (var_a2 < 0x30)
  {
    var_a1 = p + (var_a2 * 4);
    do
    {
      if (*(s32 *)(var_a1 + 0x5DC) >= 0)
      {
        var_t0 = ((s32 *)(p + 0x5DC))[var_a2];
        var_a3 = var_a2;
        break;
      }
      var_a2 += 1;
      var_a1 += 4;
    } while (var_a2 < 0x30);
  }
  if (var_t0 >= 0)
  {
    *q = var_a3;
    p = D_0042839C;
    temp_a0 = *(s32 *)(p + 0x58);
    if (temp_a0 < (var_t0 + 9))
    {
      *(s32 *)(p + 0x4C) = temp_a0 - 9;
      *(s32 *)(D_0042839C + 0x48) = var_t0 - *(s32 *)(D_0042839C + 0x4C);
    }
    else
    {
      *(s32 *)(p + 0x4C) = var_t0;
      *(s32 *)(D_0042839C + 0x48) = 0;
    }
    return 1;
  }
  return 0;
}
