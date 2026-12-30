#include "m2c_prelude.h"

void register_tcb(void *fn, int a1, int a2, int a3, int t0, void *t1);
extern void func_00260510();
extern void func_00260520();
extern void func_00260560();
extern char D_004225B8[];
extern char D_004225C8[];
extern char D_004225D8[];

void func_00260890(void)
{
  register_tcb(&func_00260560, 0, 0x3800, 0x400, 0x800002, D_004225B8);
  register_tcb(&func_00260520, 0, 0x3900, 0x400, 0x800002, D_004225C8);
  register_tcb(&func_00260510, 0, 0x39F0, 0x400, 0x800002, D_004225D8);
}
