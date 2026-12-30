#include "m2c_prelude.h"

s32 *register_tcb(void *, s32, s32, s32, s32, void *);
extern void *D_00427A5C;
extern void func_00260B50();
extern s32 D_00422610[];

s32 func_00260BE0(void *arg0, void *arg1)
{
  s32 temp_s0;
  temp_s0 = *(*((s32 **) (((s8 *) arg1) + 0x2C)));
  if ((*((s16 *) (((s8 *) D_00427A5C) + 0x916))) == 0)
  {
    register_tcb(&func_00260B50, 0, 0x3900, 0x400, 0x800002, D_00422610)[12] = temp_s0;
  }
  return 1;
}
