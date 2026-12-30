#include "m2c_prelude.h"

extern void *D_004284E8;

s32 func_002D2E50(void)
{
  s8 *p = (s8 *) D_004284E8;
  s32 *c = (s32 *) (p + 0x20);
  s8 *q = *(s8 **) p;
  if (*(s16 *) (p + 0x32) != -1 && *(s16 *) (q + 0xCAE) == 0x28)
  {
    *c = *c + 1;
  }
  return *c >= 1;
}
