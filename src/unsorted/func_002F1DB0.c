#include "m2c_prelude.h"

void func_002F11C0(void *a, f32 b);
extern f32 D_0042803C;
extern void func_002F1CC0();

void func_002F1DB0(void *arg0)
{
  u8 *s0 = (u8 *)arg0 + 0x30;
  f32 t;
  void *fp;
  f32 temp_f1 = *((f32 *)(((s8 *)arg0) + 0x34));
  func_002F11C0(s0, temp_f1 / 50.0f);
  t = *((f32 *)(s0 + 4)) - D_0042803C;
  *((f32 *)(s0 + 4)) = t;
  if (t < 0.0f)
  {
    *((f32 *)(s0 + 4)) = 50.0f;
    if (func_002F1CC0 == 0U)
    {
      fp = 0;
    }
    else
    {
      fp = (void *)func_002F1CC0;
    }
    *((void **)(((s8 *)arg0) + 0x1C)) = fp;
  }
}
