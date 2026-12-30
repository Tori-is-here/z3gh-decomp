#include "m2c_prelude.h"

extern void *D_00427A04;

void func_0021EB50(f32 fparg0, f32 fparg1, f32 fparg2)
{
  s8 *new_var;
  new_var = (s8 *) D_00427A04;
  *((f32 *) (new_var + 0x10A0)) = fparg0;
  new_var = new_var;
  *((f32 *) (new_var + 0x10A4)) = fparg1;
  *((f32 *) (new_var + 0x10A8)) = fparg2;
}
