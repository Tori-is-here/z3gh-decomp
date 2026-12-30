#include "m2c_prelude.h"

extern M2C_UNK func_002B1B00[];
extern M2C_UNK D_004284B8;
extern f32 D_004284C0;

s32 func_002B1B50(u8 *arg0)
{
  f32 *temp_v0;
  u8 *temp_a0;
  *((M2C_UNK **) (((s8 *) arg0) + 0x10)) = &(*func_002B1B00);
  *((s32 *) ((u8 *) &D_004284B8 + ((*((s32 *) (((s8 *) (*((u8 **) (((s8 *) arg0) + 0)))) + 0))) * 4))) = 0;
  temp_a0 = *((u8 **) (((s8 *) arg0) + 0));
  if ((*((s32 *) (((s8 *) temp_a0) + 0xC))) != 3)
  {
    temp_v0 = (f32 *) ((u8 *) &D_004284B8 + ((*((s32 *) (((s8 *) temp_a0) + 0))) * 4));
    *temp_v0 += D_004284C0;
  }
  return 3;
}
