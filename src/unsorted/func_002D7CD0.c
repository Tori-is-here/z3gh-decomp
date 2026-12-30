#include "m2c_prelude.h"

extern s32 D_00427D54;
extern s32 D_00427D58;
extern s32 D_00427D5C;
extern u8 *g_render_data_base;
extern s32 D_00576750[];

void func_002D7CD0(void)
{
  s32 i;
  s32 *p;
  s32 v;

  i = 0;
  if (0 < *((s32 *) (((s8 *) g_render_data_base) + 0x8918)))
  {
    p = D_00576750;
    do
    {
      v = p[0];
      if (v != 0)
      {
        p[0] = v + 1;
        if (D_00427D54 < v + 1)
        {
          p[0] = 0;
        }
      }
      v = p[1];
      if (v != 0)
      {
        p[1] = v + 1;
        if (D_00427D58 < v + 1)
        {
          p[1] = 0;
        }
      }
      v = p[2];
      if (v != 0)
      {
        p[2] = v + 1;
        if (D_00427D5C < v + 1)
        {
          p[2] = 0;
        }
      }
      p += 10;
      i++;
    }
    while (i < *((s32 *) (((s8 *) g_render_data_base) + 0x8918)));
  }
}
