#include "m2c_prelude.h"

M2C_UNK adjust_gs_display_origin();
extern s16 D_00496098[];

void func_002EB0F0(void)
{
  s16 *p = D_00496098;
  adjust_gs_display_origin(((0, p))[15], p[16]);
}
