#include "m2c_prelude.h"

M2C_UNK func_00289150();
M2C_UNK func_00289280();
M2C_UNK func_002A7430();
s32 func_002A7DD0();
M2C_UNK func_002A7DE0();
extern void *D_00428480;
extern void func_002A9850();

s32 func_002A9930(void *arg0)
{
  s32 new_var;
  s32 temp_a1;
  void *temp_s0;
  temp_s0 = D_00428480;
  temp_a1 = *((s32 *) (((s8 *) temp_s0) + 0x100));
  if (temp_a1 > 0)
  {
    new_var = temp_a1;
    func_00289280(0x9500, new_var, 1, 0x11403000);
    func_00289150(*((s32 *) (((s16 *) (((s8 *) (((s8 *) temp_s0) + 0x110)) + ((*((s32 *) (((s8 *) temp_s0) + (((((0xFC & 0xFFFFFFFFu) & 0xFFFFFFFFu) & 0xFFFFFFFFu) & 0xFFFFFFFFu) & 0xFFFFFFFFu)))) * 4))) + 0x0)));
    *((s32 *) (((s8 *) temp_s0) + 0xFC)) = (s32) ((*((s32 *) (((s8 *) temp_s0) + 0xFC))) + 1);
    func_002A7430(0);
    *((void **) (((s8 *) arg0) + 0x10)) = (void *) (&func_002A9850);
    return 3;
  }
  func_002A7DE0(func_002A7DD0(new_var) + 1);
  return 1;
}
