#include "m2c_prelude.h"
s32 calloc_001248A0();
void prepare_dual_context_records(s32);
extern volatile u32 D_0042794C, D_00427954, D_0042795C, D_00427960, D_00427964;
extern volatile s32 D_00427950, D_00427958, D_00427968, D_0042796C;
extern s32 D_00428000, D_00428004, D_00428008, D_0042800C;
extern s32 D_0042801C, D_00428020, D_00428024, D_00428028;
extern s32 D_00428094, D_00428098, D_00428114;
extern s8 D_004280DC, D_004280E0;
extern u32 D_004280F0;
extern s8 D_004364C0[], D_004364C1[], D_00436500[], D_00436501[];
void func_00146770(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6)
{
  s32 var_s0;
  s32 i;
  s8 *p;
  char new_var;
  if (!D_00428000)
  {
    D_0042801C = calloc_001248A0(0x40, arg1 << 6);
    D_00428020 = calloc_001248A0(0x40, arg2 << 6);
    switch (arg5)
    {
      case 0:
        D_00428024 = calloc_001248A0(0x40, arg1 * 0x2D0) | 0x30000000;
        break;

      case 2:
        D_00428024 = calloc_001248A0(0x40, arg1 * 0x2D0);
        break;

      case 1:
        D_00428024 = 0;
        break;

    }

    switch (arg6)
    {
      case 0:
        D_00428028 = calloc_001248A0(0x40, arg2 * 0x2D0) | 0x30000000;
        break;

      case 2:
        D_00428028 = calloc_001248A0(0x40, arg2 * 0x2D0);
        break;

      case 1:
        D_00428028 = 0;
        break;

    }

    *D_004364C0 = arg5;
    *D_004364C1 = arg5;
    *D_00436500 = arg6;
    *D_00436501 = arg6;
    D_00428004 = arg1;
    D_00428008 = arg2;
    D_00428000 = 1;
  }
  if (arg0 <= 0)
  {
    D_00427954 = D_004280F0 >> 8;
  }
  else
  {
    D_00427954 = arg0 >> 8;
  }
  switch (D_004280DC)
  {
    case 0:

    case 1:
      var_s0 = (D_00428098 + 31) & (~31);
      break;

    case 2:

    case 10:
      var_s0 = (D_00428098 + 63) & (~63);
      break;

  }

  var_s0 = D_004280E0 * (D_00428094 * var_s0);
  D_0042795C = ((((((u32) (D_00428114 + var_s0)) >> 2) + 0x7FF) >> 11) << 13) >> 8;
  D_00427964 = D_0042795C;
  D_00427968 = (var_s0 = arg3);
  new_var = var_s0;
  D_0042796C = arg4;
  D_00427960 = D_0042795C + D_00427954;
  if (D_00427960 < (u32)((0x3FC0 - D_0042796C) - D_00427968))
  {
    D_00427958 = ((0x3FC0 - D_0042796C) - D_00427968) - D_00427960;
    D_0042800C = -1;
  }
  else
  {
    D_00427954 = ((0x3FC0 - D_0042796C) - D_00427968) - D_0042795C;
    D_00427958 = 0;
    D_00427960 = D_0042795C;
    D_0042800C = 0;
  }
  D_0042794C = D_00427954;
  D_00427950 = D_00427958;
  p = D_004364C0;
  for (i = 0; i < 2; i++, p += 0x40)
  {
    *((s16 *) (p + 0x12)) = 0;
    *((s16 *) (p + 0x14)) = 0;
    *((s16 *) (p + 0x16)) = 0;
    *((s32 *) (p + 0x1C)) = 0;
    *((s32 *) (p + 0x20)) = 0;
    *((s32 *) (p + 0x18)) = 0;
  }

  prepare_dual_context_records(2);
}
