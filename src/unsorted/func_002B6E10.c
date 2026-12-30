#include "m2c_prelude.h"

void func_002B6BE0(void *arg0, void *arg1);

void func_002B6E10(void *arg0, void *arg1)
{
  *(f32 *)((s8 *)arg0 + 0x30) = *(f32 *)((s8 *)(*(void **)((s8 *)arg1 + 0x2C)) + 12);
  *(void **)((s8 *)arg0 + 0x10) = (void *)func_002B6BE0;
  func_002B6BE0(arg0, arg1);
}
