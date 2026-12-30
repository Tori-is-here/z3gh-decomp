#include "m2c_prelude.h"

extern struct { void *ptr; char padding[8]; } D_0055ECC4;

void func_0029F180(int arg0)
{
  s8 *new_var;
  new_var = (s8 *) D_0055ECC4.ptr;
  *((s32 *) (new_var + 0x11D4)) = arg0;
  *((s32 *) (new_var + 0x11D8)) = arg0;
}
