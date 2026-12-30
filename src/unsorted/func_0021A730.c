#include "m2c_prelude.h"

void register_tcb(void *fn, int a1, int a2, int a3, int t0, void *t1);
extern void func_00218FE0();
extern void func_002191A0();
extern char D_00421328[];
extern char D_00421330[];

void func_0021A730(void)
{
  register_tcb(&func_002191A0, 0, 0x5A00, 0x400, 0x40002, D_00421328);
  register_tcb(&func_00218FE0, 0, 0x3780, 0x400, 0x40002, D_00421330);
}
