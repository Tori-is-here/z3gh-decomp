#include "m2c_prelude.h"

void *register_tcb(void *a0, s32 a1, s32 a2, s32 a3, s32 t0, void *t1);
extern void func_001B1740();
extern char D_0041FA80[];

void func_001B3090(void)
{
  s32 *new_var;
  new_var = (s32 *) (((s8 *) register_tcb(&func_001B1740, 0, 0x4000, 0x20, 0x80000000, D_0041FA80)) + 0x30);
  *new_var = 5;
}
