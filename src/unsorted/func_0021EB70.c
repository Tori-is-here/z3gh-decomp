#include "m2c_prelude.h"

extern u8 *D_00427A04;

void func_0021EB70(s32 arg0, f32 fparg0, f32 fparg1, f32 fparg2)
{
  u8 *p = D_00427A04;
  *(s32 *)(p + 0x107C) = arg0;
  *(s32 *)(p + 0x1080) = 0;
  *(f32 *)(p + 0x108C) = fparg1 - fparg0;
  *(f32 *)(p + 0x1084) = fparg0;
  *(f32 *)(p + 0x1088) = fparg1;
  *(f32 *)(p + 0x1090) = fparg2;
  if (arg0 == 0 || arg0 == 3)
    *(s32 *)(p + 0x1078) = 3;
  else
    *(s32 *)(p + 0x1078) = 2;
}
