#include "m2c_prelude.h"

void func_002BD930(void);
void func_002FD100(void);
u8 *allocate_pool_block(s32, s32, void *, s32);
void memset_00125858(void *, s32, s32);
u8 *register_tcb(void *, s32, s32, s32, s32, void *);
extern s32 D_00427008[];
extern s32 D_00426FF8[];
extern u8 *D_00428548;
extern void func_002FA6D0();

u8 *func_002FAAE0(s16 arg0)
{
  s16 *p;
  u8 *t;
  u8 *g;
  g = D_00428548;
  *(u8 **)(g + 0xC) = t = register_tcb(func_002FA6D0, 0, 0x2800, 8, 2, D_00426FF8);
  *(s16 **)(t + 0x30) = p = (s16 *)allocate_pool_block(0x24C, 0, D_00427008, 0xB0);
  memset_00125858(p, 0, 0x24C);
  p[0] = 1;
  p[1] = -1;
  p[5] = arg0 + 0x1E;
  p[6] = 0;
  p[7] = 0;
  func_002BD930();
  func_002FD100();
  return t;
}
