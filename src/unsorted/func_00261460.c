#include "m2c_prelude.h"

void func_002116B0(s32 a0, f32 a1, f32 a2, f32 a3, f32 a4);
void *register_tcb(void *a0, s32 a1, s32 a2, s32 a3, s32 a4, void *a5);
extern u8 D_00422670[];
extern s8 D_00428074;
extern void *g_render_data_base;
extern void func_00261380();

typedef struct {
  s32 f0;
  f32 f4;
  f32 f8;
  f32 fC;
  f32 f10;
  f32 f14;
  s32 f18;
} TCB;

s32 func_00261460(void *arg0, void *arg1)
{
  TCB *t;
  f32 var_f0;
  void *temp_v0;
  s32 temp_s2;
  s32 temp_s1;
  s32 temp_s0;
  u8 *data;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  temp_s2 = *((s32 *) (((s8 *) temp_v0) + 0x18));
  temp_s0 = *((s32 *) (((s8 *) temp_v0) + 4));
  temp_s1 = *((s32 *) temp_v0);
  t = (TCB *) temp_v0;
  func_002116B0(t->f18, t->f14, t->f10, t->fC, t->f8);
  temp_v0 = register_tcb(&func_00261380, 0, temp_s1, 0x400, 0x800002, D_00422670);
  data = (u8 *)temp_v0 + 0x30;
  *(s32 *)data = temp_s2;
  if (g_render_data_base != 0)
  {
    var_f0 = *((f32 *) (((s8 *) g_render_data_base) + 0x8930));
  }
  else
  {
    var_f0 = (D_00428074 != 3) ? 1.0f : 1.2f;
  }
  *(f32 *)(data + 4) = -var_f0;
  *(f32 *)(data + 8) = (f32) temp_s0;
  return 1;
}
