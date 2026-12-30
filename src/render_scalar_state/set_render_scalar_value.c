#include "m2c_prelude.h"

extern f32 g_render_scalar_value;
extern s8 D_00428074;

void set_render_scalar_value(f32 fparg0)
{
  f32 var_f12;
  var_f12 = fparg0;
  if (var_f12 < 0.0f)
  {
    if (D_00428074 != 3)
    {
      var_f12 = 1.0f;
    }
    else
    {
      var_f12 = 1.2f;
    }
    var_f12 = var_f12;
  }
  g_render_scalar_value = var_f12;
}
