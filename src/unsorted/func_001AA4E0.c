#include "m2c_prelude.h"

void retire_tcb_records_by_masks(s32 a0, s32 a1, s32 a2);

void func_001AA4E0(void)
{
  retire_tcb_records_by_masks(0x20, 0x20000000, 1);
}
