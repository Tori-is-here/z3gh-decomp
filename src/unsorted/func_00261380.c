#include "m2c_prelude.h"

void func_00210DF0(s32);
void retire_tcb_record(unsigned int);
extern s8 D_00428074;
extern u8 *g_render_data_base;

void func_00261380(void *arg0)
{
  u8 *g = g_render_data_base;
  f32 *p = (f32 *) (((u8 *) arg0) + 0x30);
  s32 busy;
  f32 step;
  f32 t;
  if (g != 0)
  {
    busy = *((s32 *) (g + 0x892C));
  }
  else
  {
    busy = 0;
  }
  if (busy != 0)
  {
    return;
  }
  if (p[2] != (-1.0f))
  {
    if (g != 0)
    {
      step = *((f32 *) (g + 0x8930));
    }
    else
    {
      step = (D_00428074 != 3) ? (1.0f) : (1.2f);
    }
    t = p[1] + step;
    p[1] = p[1] + step;
    if (!(t < p[2]))
    {
      retire_tcb_record((unsigned int)arg0);
    }
  }
  func_00210DF0(*(s32 *)p);
}
