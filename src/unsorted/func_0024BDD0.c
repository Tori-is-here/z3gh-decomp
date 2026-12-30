#include "m2c_prelude.h"

M2C_UNK func_0020B650();
M2C_UNK unregister_callback_record_by_address();

void func_0024BDD0(void *arg0)
{
  u8 *p = ((u8 *) arg0) + 0x30;
  if ((arg0 && arg0) && arg0)
  {
  }
  func_0020B650(*((s32 *) (((s8 *) arg0) + 0x38)));
  if ((*((s32 *) (((s8 *) (*((void **) (p + 8)))) + 0x38))) < 0)
  {
    unregister_callback_record_by_address(arg0);
  }
}
