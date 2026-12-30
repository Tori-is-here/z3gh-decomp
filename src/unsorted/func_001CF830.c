#include "m2c_prelude.h"

typedef struct { u8 pad[0x8974]; u8 *arr[4]; } G;
extern G *g_render_data_base;

typedef struct { f32 f0; s32 f4; s32 f8; s32 fC; } S1;

s32 func_001CF830(void *arg0, void *arg1)
{
  S1 *p = *((S1 **) (((u8 *) arg1) + 0x2C));
  s32 b = p->f4;
  s32 a = p->f8;
  f32 f = ((float) p->f0) / 360.0f;
  u8 *o = g_render_data_base->arr[p->fC];
  *((s8 *) (o + 0x1A5E)) = a;
  *((s8 *) (o + 0x1A5F)) = b;
  *((s32 *) (o + 0x1A60)) = (s32) (65536.0f * f);
  return 1;
}
