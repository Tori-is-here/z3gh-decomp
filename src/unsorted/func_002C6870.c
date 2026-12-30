#include "m2c_prelude.h"

M2C_UNK func_002C5FB0();
extern void *D_00427D24;

void func_002C6870(void *arg0)
{
  *((s16 *) (((s8 *) arg0) + 0x2A)) = 1;
  *((s16 *) (((s8 *) arg0) + 0x2C)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x24)) = 0x400010;
  func_002C5FB0((((s8 *) D_00427D24) + ((*((s32 *) (((s8 *) D_00427D24) + 0x1AC))) << 2)) + 0x160, arg0);
}
