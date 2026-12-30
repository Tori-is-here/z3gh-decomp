#include "m2c_prelude.h"

extern void *D_00427D24;

void func_002C6810(void *arg0)
{
  s32 temp_a0;
  temp_a0 = *((s32 *) (((s8 *) arg0) + 0x14));
  switch (temp_a0)
  {
    case 0:
      *((s32 *) (((s8 *) D_00427D24) + 0x1C0)) = (s32) ((*((s32 *) (((s8 *) D_00427D24) + 0x1C0))) | 1);
      *((s32 *) (((s8 *) D_00427D24) + 0x1C4)) = 0;
      return;
      return;

    case 1:
      *((s32 *) (((s8 *) D_00427D24) + 0x1C0)) = (s32) ((*((s32 *) (((s8 *) D_00427D24) + 0x1C0))) & (~1));
      *((s32 *) (((s8 *) D_00427D24) + 0x1C4)) = 0;

  }

}
