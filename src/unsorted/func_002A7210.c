#include "m2c_prelude.h"

extern void *D_0042847C;

void func_002A7210(s32 arg0, s32 arg1, void *arg2)
{
  void *temp_v1;
  s32 *tbl = *((s32 **) (((u8 *) D_0042847C) + 0x48));
  temp_v1 = (void *) (tbl[arg0] + ((arg1 * 4) * 56));
  *((f32 *) (((s8 *) temp_v1) + 4)) = (f32) (*((f32 *) (((s8 *) arg2) + 0)));
  *((f32 *) (((s8 *) temp_v1) + 0xC)) = (f32) (*((f32 *) (((s8 *) arg2) + 4)));
  *((f32 *) (((s8 *) temp_v1) + 8)) = (f32) (*((f32 *) (((s8 *) arg2) + 8)));
  *((s32 *) (((s8 *) temp_v1) + 0x10)) = 0;
  *((s32 *) (((s8 *) temp_v1) + 0x14)) = 0;
}
