#include "m2c_prelude.h"

void func_002F0BA0(void *arg0, f32 arg1);
extern f32 D_0042803C;
extern void func_002F1840();

void func_002F18C0(void *arg0)
{
  void *var_v1;
  void *temp_s0;
  s8 *new_var;
  f32 temp_f1;
  temp_s0 = ((u8 *) arg0) + 0x30;
  func_002F0BA0(temp_s0, (50.0f - (*((f32 *) (((s8 *) arg0) + 0x34)))) / 50.0f);
  new_var = (s8 *) temp_s0;
  temp_f1 = (*((f32 *) (new_var + 4))) - D_0042803C;
  *((f32 *) (new_var + 4)) = temp_f1;
  if (temp_f1 < 0.0f)
  {
    *((f32 *) ((s8 *) temp_s0 + 4)) = 120.0f;
    if ((&func_002F1840) == (void *) 0)
    {
      var_v1 = (void *) 0;
    }
    else
    {
      var_v1 = (void *) func_002F1840;
    }
    *((void **) ((s8 *) arg0 + 0x1C)) = var_v1;
  }
}
