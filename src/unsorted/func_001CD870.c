#include "m2c_prelude.h"

u8 *register_tcb(void *, s32, s32, s32, s32, void *);
extern s32 func_001CC130[];
extern s32 func_001CC160[];
extern s32 D_004208C0[];

s32 func_001CD870(u8 **arg0, u8 *arg1)
{
  u8 *p = *arg0;
  s32 *q = *((s32 **) (arg1 + 0x2C));
  s32 a = q[0];
  s32 b = q[1];
  u8 *r = register_tcb(func_001CC160, 0, *((s32 *) ((*arg0) + 0x10)), *((s32 *) ((*arg0) + 0x14)), *((s32 *) (p + 0x18)), D_004208C0);
  *((s32 *) (r + 0x30)) = 0;
  *((f32 *) (r + 0x34)) = (f32) a;
  *((s32 **) (r + 0x38)) = func_001CC130;
  *((s32 *) (r + 0x3C)) = 1;
  *((s32 *) (r + 0x40)) = b;
  return 1;
}
