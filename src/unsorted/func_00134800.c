#include "m2c_prelude.h"

extern volatile f32 D_00427930;
extern volatile f32 D_00427ED8;

void func_00134800(f32 fparg0, f32 fparg1)
{
  D_00427ED8 = 255.0f - fparg0;
  D_00427930 = 255.0f - fparg1;
}
