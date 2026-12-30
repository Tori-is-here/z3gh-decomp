#include "m2c_prelude.h"

M2C_UNK func_0020B650();
extern void *D_0051E280[];

s32 func_0020CDB0(s32 arg0)
{
  void **temp_s0;
  void *temp_s1;
  temp_s0 = &D_0051E280[arg0];
  temp_s1 = *temp_s0;
  if (temp_s1 != ((void *) 0))
  {
    func_0020B650(temp_s1);
    if ((*((s32 *) (((s8 *) temp_s1) + 0x38))) < 0)
    {
      *(&D_0051E280[arg0]) = (void *) 0;
      return 1;
      *temp_s0 = (void *) 0;
    }
  }
  return 0;
  *temp_s0 = (void *) 0;
}
