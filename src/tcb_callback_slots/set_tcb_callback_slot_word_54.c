#include "m2c_prelude.h"

extern s32 D_00428154;

void set_tcb_callback_slot_word_54(s32 arg0, s32 arg1)
{
  unsigned int new_var3;
  unsigned int new_var;
  int new_var2;
  new_var = D_00428154;
  new_var3 = new_var;
  new_var2 = arg0 * 0x5C;
  *((s32 *) (((s8 *) (new_var2 + new_var3)) + 0x54)) = arg1;
}
