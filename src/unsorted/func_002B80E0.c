#include "m2c_prelude.h"

extern s8 D_0046A5B1[];
extern s8 D_0046A5CA[];
extern M2C_UNK D_00496120[];

s32 func_002B80E0(s32 arg0)
{
  int new_var3;
  u8 *temp_a0;
  int new_var;
  char new_var5;
  u8 **new_var4;
  int new_var2;
  temp_a0 = (&(*D_00496120)) + (arg0 * 0xA);
  switch (*D_0046A5B1)
  {
    case 1:
      if (!(temp_a0[0xB] & 0x40))
        return 0;
      goto block_10;

    default:

    case 0:

    case 4:

    case 5:
      goto block_10;

    case 6:
      goto block_10;

    case 2:
      if (!((*((u8 *) (((s8 *) temp_a0) + 0xB))) & 0x80))
    {
      return 0;
    }
      goto block_10;

    case 3:
      if ((!((*((u8 *) (((s8 *) temp_a0) + 0xB))) & 0x10)) && ((*D_0046A5CA) != 3))
    {
      return 0;
    }
      block_10:
    return 1;


  }

}
