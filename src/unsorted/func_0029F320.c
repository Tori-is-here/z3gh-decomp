#include "m2c_prelude.h"

s32 register_tcb(void *, s32, s32, s32, s32, void *);
extern s32 D_0055EC60[];
extern s32 D_00423170[];
extern void func_0029EB20();

void func_0029F320(void)
{
  *D_0055EC60 = register_tcb(func_0029EB20, 0, 0x9000, 2, 0x20000, D_00423170);
}
