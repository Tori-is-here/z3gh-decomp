#include "m2c_prelude.h"

M2C_UNK func_00289150();
s32 func_00289170();
M2C_UNK func_002891A0();
M2C_UNK func_00289280();
M2C_UNK func_002A7430();
s32 func_002A7DD0();
M2C_UNK func_002A7DE0();
extern void *D_00428480;

s32 func_002A9850(void *arg0)
{
  s32 temp_s1_2;
  void *temp_s0;
  void *temp_s1;
  void *var_a0;
  s8 *new_var;
  var_a0 = arg0;
  temp_s0 = D_00428480;
  temp_s1 = var_a0;
  new_var = (s8 *) temp_s0;
  if ((*((s32 *) (new_var + 0xFC))) >= (*((s32 *) (new_var + 0xF8))))
  {
    temp_s1_2 = func_00289170();
    var_a0 = (void *) 1;
    if (temp_s1_2 >= 8)
    {
      func_002A7430(1);
      func_002A7DE0(func_002A7DD0() + 1);
      *((s32 *) (((s8 *) temp_s1) + 0x10)) = 0;
      return 1;
    }
  }
  if (func_00289170(var_a0) >= 8)
  {
    temp_s1_2 = *(s32 *) (((*(s32 *) (new_var + 0xFC) << 2) + (u32) new_var) + 0x100);
    func_002891A0();
    func_00289280(0x9500, temp_s1_2, 1, 0x11403000);
    func_00289150(*(s32 *) (((*(s32 *) (new_var + 0xFC) << 2) + (u32) new_var) + 0x110));
    *((s32 *) (new_var + 0xFC)) = (s32) ((*((s32 *) (new_var + 0xFC))) + 1);
  }
  return 3;
}
