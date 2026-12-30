#include "m2c_prelude.h"

typedef struct { s32 pad[8]; s32 a; s32 b; s16 c; s16 pad2; s32 pad3[3]; } Msg;
M2C_UNK func_002481B0(s32, Msg *);
extern s8 *g_render_data_base;

s32 func_001CC4D0(void *arg0, void *arg1)
{
  s8 *new_var;
  Msg m;
  s32 *p = *((s32 **) (((s8 *) arg1) + 0x2C));
  s32 a3 = p[0];
  s32 a2 = p[1];
  new_var = g_render_data_base + 0x8974;
  m.a = *((s32 *) ((*((s8 **) (new_var + (p[2] * 4)))) + 0x1350));
  m.c = a3;
  m.b = a2;
  func_002481B0(8, &m);
  return 1;
}
