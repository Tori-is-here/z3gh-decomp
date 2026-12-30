#include "m2c_prelude.h"

void set_fade_step(f32);
extern f32 D_0042803C;
extern void *D_00428480;

s32 func_002ABE00(void *arg0)
{
  s8 *p = (s8 *) D_00428480;
  if (*(s32 *)(p + 0x144) == 1)
  {
    *(s32 *)((s8 *)arg0 + 0x10) = 0;
    *(s32 *)(p + 0x144) = 0;
    set_fade_step(0.01f * D_0042803C);
    return 1;
  }
  return 3;
}
