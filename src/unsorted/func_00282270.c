#include "m2c_prelude.h"

extern s16 D_00422B80[];

void func_00282270(void *arg0, s64 arg1)
{
  s8 *p;
  s16 *t;
  if ((t = arg0) != 0)
  {
    s64 acc;
    s32 i;
    p = *((s8 **) (((s8 *) t) + 0x30));
    acc = 0;
    i = 0;
    t = D_00422B80;
    for (; i < 0x2C; i++, t++)
    {
      if (arg1 & (((s64) 1) << i))
      {
        if ((*t) != (-1))
        {
          acc |= ((s64) 1) << (*t);
        }
      }
    }

    *((s64 *) (p + 0x18)) |= acc & (*((s64 *) (p + 0x20)));
  }
}
