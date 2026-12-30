#include "m2c_prelude.h"

void func_001AA260(void);
void register_tcb(void *fn, s32 a, s32 b, s32 c, u32 d, void *e);
extern void func_001A9F20();
extern u8 D_0041F840[];

void func_001AA4F0(void)
{
  register_tcb(&func_001A9F20, 0, 0x5500, 0x20, 0x20000002, D_0041F840);
  func_001AA260();
}
