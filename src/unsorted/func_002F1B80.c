#include "m2c_prelude.h"

M2C_UNK func_002F0F80(void *arg0, f32 arg1);
extern f32 D_0042803C;
extern void func_002F1A90();

void func_002F1B80(void *arg0)
{
  u8 *s0;
  f32 t;
  void *fp;
  s0 = (u8 *) arg0 + 0x30;
  func_002F0F80(s0, *((f32 *) ((u8 *) arg0 + 0x34)) / 50.0f);
  t = *((f32 *) (s0 + 4)) - D_0042803C;
  *((f32 *) (s0 + 4)) = t;
  if (t < 0.0f)
  {
    *((f32 *) (s0 + 4)) = 50.0f;
    if (func_002F1A90 == 0U)
    {
      fp = 0;
    }
    else
    {
      fp = (void *) func_002F1A90;
    }
    *((void **) ((u8 *) arg0 + 0x1C)) = fp;
  }
}
