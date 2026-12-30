#include "m2c_prelude.h"

extern void *D_0042847C;

void func_002A73A0(s32 arg0, s32 arg1, s32 arg2)
{
  s8 *base = *((s8 **) (((s8 *) D_0042847C) + 0x48));
  s32 *ent = *((s8 **) (base + (arg0 * 4)));
  *((ent + (arg1 * 0x38)) + 0xC) = arg2;
}
