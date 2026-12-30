#include "m2c_prelude.h"

extern f32 D_004284C0;
extern M2C_UNK D_00570B10[];

s32 func_002B3E70(s32 **arg0, void *arg1)
{
  void *temp_a3;
  temp_a3 = *((void **) (((s16 *) arg1) + 0x16));
  *((f32 *) (((s32 *) ((((*((s32 *) (((s8 *) temp_a3) + 4))) + 1) * 0xC) + ((&D_00570B10) + ((((*(*arg0)) * 9) << 2) & 0xFFFFFFFF)))) + 0x5)) = (f32) ((*((f32 *) (((s8 *) temp_a3) + 0))) * D_004284C0);
  return 1;
}
