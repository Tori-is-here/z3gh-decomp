#include "m2c_prelude.h"

M2C_UNK func_00319730();
extern f32 D_0042803C;

void func_00319960(void *arg0)
{
  f32 temp_f1;
  s8 *new_var;
  void *temp_s0;
  volatile unsigned char new_var2;
  temp_s0 = ((u8 *) arg0) + 0x30;
  func_00319730(temp_s0);
  temp_f1 = (*((f32 *) (((s8 *) temp_s0) + 0x14))) + D_0042803C;
  *((f32 *) (((s8 *) temp_s0) + 0x14)) = temp_f1;
  if (!(temp_f1 < (*((f32 *) (((s8 *) temp_s0) + 0x10)))))
  {
    new_var = (s8 *) temp_s0;
    *((s16 *) (new_var + 0xC)) = (s16) ((*((s16 *) (new_var + 0xC))) + 1);
    if ((*((s16 *) (new_var + 0xC))) < (*((s16 *) (new_var + 8))))
    {
      temp_f1 = *((f32 *) (new_var + 0x10));
      *((f32 *) (new_var + 0x14)) = (f32) ((*((f32 *) (new_var + 0x14))) - temp_f1);
      return;
    }
    ;
    *((s32 *) (((s8 *) arg0) + 0x1C)) = 0;
  }
}
