#include "m2c_prelude.h"

s32 func_00144EF0(void *);
extern s32 D_00570C30[4096];

s32 func_002B3440(void *arg0, void *arg1)
{
  s8 *new_var;
  struct 
  {
    s32 id;
    s32 value;
    s32 other;
  } local;
  s32 index;
  s32 *new_var2;
  s32 id;
  s32 *entry;
  s32 *p0;
  s32 *p1;
  p0 = *((s32 **) arg0);
  p1 = *((s32 **) (((s8 *) arg1) + 0x2C));
  index = *p0;
  id = *p1;
  new_var = ((s8 *) D_00570C30) + (index * 0x240);
  new_var2 = (s32 *) (new_var + ((id + 15) * 0x24));
  local.id = id;
  entry = new_var2;
  local.value = entry[2];
  local.other = entry[1];
  if (func_00144EF0(&local))
  {
    *((s32 (**)(void *, void *)) (((s8 *) arg0) + 0x10)) = func_002B3440;
    return 3;
  }
  *((s32 (**)(void *, void *)) (((s8 *) arg0) + 0x10)) = 0;
  return 1;
}
