#include "m2c_prelude.h"

extern f32 D_00428434;
extern s32 D_00428444;

typedef struct { s32 pad[7]; s32 field1c; } S_old_0028DDF0;

void func_00294200(void *arg0)
{
  S_old_0028DDF0 *p = (S_old_0028DDF0 *) arg0;
  s32 var_v1;
  if (D_00428434 == 1.0f)
  {
    if (D_00428444 == 0)
      var_v1 = 0;
    else
      var_v1 = D_00428444;
    p->field1c = var_v1;
  }
}
