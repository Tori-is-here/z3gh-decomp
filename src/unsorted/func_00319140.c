#include "m2c_prelude.h"

void func_002BD930(void);
u8 *allocate_pool_block(s32, s32, void *, s32);
void memset_00125858(void *, s32, s32);
u8 *register_tcb(void *, s32, s32, s32, s32, void *);
extern s8 D_00427678[];
extern s8 D_00427690[];
extern s16 D_0057881E[];
extern s16 D_00578822[];
extern void func_00318C10();

u8 *func_00319140(u8 arg0, u8 arg1, u8 arg2)
{
  u8 *p;
  u8 *temp_s0;
  temp_s0 = register_tcb(&func_00318C10, 0, 0x2800, 8, 2, D_00427678);
  *(u8 **)(temp_s0 + 0x30) = (p = allocate_pool_block(0x6F8, 0, D_00427690, 0x9B));
  memset_00125858(p, 0, 0x6F8);
  *(s16 *)(p + 0) = 1;
  *(s16 *)(p + 2) = -1;
  *(u8 *)(p + 0xA) = arg0;
  *(u8 *)(p + 0xB) = arg1;
  *(u8 *)(p + 0xC) = arg2;
  *(s8 *)(p + 0xD) = 0;
  *(s8 *)(p + 0xE) = -1;
  *(s16 *)(p + 0x10) = 0;
  *(s32 *)(p + 0x18) = 0x3F800000;
  *(s16 *)(p + 0x14) = D_0057881E[*(s8 *)(p + 0xB)];
  *(s16 *)(p + 0x12) = D_00578822[*(s8 *)(p + 0xB)];
  func_002BD930();
  return temp_s0;
}
