#include "m2c_prelude.h"

void *func_002A4F30(s32, s32, s32, s32);
s32 create_character_resource_context(s32, s32, s32, s32, s32);

u8 *func_002A5070(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6)
{
  s32 v = 0;
  void *p;
  if (a0 != -1)
  {
    v = create_character_resource_context(a0, a1, a2, a3, 1);
  }
  p = func_002A4F30(v, a4, a5, a6);
  if (p != 0)
  {
    *((s8 *) p + 0x2B8) = 1;
  }
  return p;
}
