#include "m2c_prelude.h"

typedef struct { s32 idx; s32 pos; s32 s8; s32 sc; s32 s10; f32 s14; } O;

f32 distance_between_xyz_points(s32, s32);
extern f32 D_00427D60;
extern u8 *g_render_data_base;
extern s32 D_00576750[];
extern s32 D_0057675C[];
extern f32 D_00576760[];
extern s32 *D_00576764[];

s32 func_002D75D0(O *o)
{
  f32 f;
  s32 *p = &D_0057675C[o->idx * 10];
  if (*p != 0)
    return 0;
  *p = *p + 1;
  D_00576764[o->idx * 10] = &D_00576750[o->idx * 10] + 6;
  o->s8 = 9;
  o->sc = 0;
  o->s10 = 0;
  f = D_00427D60 / distance_between_xyz_points(*(s32 *)(g_render_data_base + 0x264), o->pos);
  if (f > 1.0f)
    f = 1.0f;
  else
    f = f;
  o->s14 = f;
  D_00576760[o->idx * 10] = f;
  return 1;
}
