#include "m2c_prelude.h"

void func_001AA260();
void register_tcb(void *fn, s32 a, s32 b, s32 c, s32 d, void *e);
void retire_tcb_records_by_masks(s32 a, s32 b, s32 c);
extern void func_001A9F20();
extern u8 D_0041F840[];

void func_001AA480(void)
{
  retire_tcb_records_by_masks(0x20, 0x20000000, 1);
  register_tcb(&func_001A9F20, 0, 0x5500, 0x20, 0x20000002, D_0041F840);
  func_001AA260();
}
