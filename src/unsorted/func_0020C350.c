#include "m2c_prelude.h"

extern u8 D_004D3470[], D_004D3480[], D_004D3490[];
extern u8 D_004D34A0[], D_004D34B0[], D_004D34C0[];

void func_0020C350(u8 *a, u8 *b, u8 *c)
{
  u8 *dst;
  u8 *src;
  dst = D_004D34A0;
  src = D_004D3470;
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  dst = D_004D34B0;
  src = D_004D3480;
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  dst = D_004D34C0;
  src = D_004D3490;
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  src = D_004D3470;
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(a)
sqc2 vf1, 0(src)
}
  src = D_004D3480;
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(b)
sqc2 vf1, 0(src)
}
  src = D_004D3490;
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(c)
sqc2 vf1, 0(src)
}
}
