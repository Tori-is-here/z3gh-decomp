#include "m2c_prelude.h"

M2C_UNK memcpy_001256A0(void *dst, void *src, s32 n);
extern M2C_UNK D_0040B7B0[];

void func_002580A0(s32 arg0, s32 arg1)
{
  memcpy_001256A0((void *)arg1, (s8 *)D_0040B7B0 + (arg0 * 0x10), 0x10);
}
