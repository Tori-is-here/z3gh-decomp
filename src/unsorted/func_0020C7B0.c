#include "m2c_prelude.h"

M2C_UNK func_0020A9F0();
M2C_UNK recycle_descriptor_processing_record();
extern s32 D_00428244;
extern M2C_UNK D_004D5500[];
extern u8 *D_0051DF00[];
extern M2C_UNK D_0051DF40[];

void func_0020C7B0(void)
{
  int new_var2;
  int new_var;
  u8 *var_s0;
  u8 *var_s1;
  var_s0 = D_0051DF00[0];
  if (var_s0 != (&(*D_0051DF40)))
  {
    do
    {
      if ((*((s32 *) (((s8 *) var_s0) + 0x38))) <= 0)
      {
        var_s1 = *((u8 **) (((s8 *) var_s0) + 0x30));
        if (var_s1 != ((u8 *) 0))
        {
          do
          {
            recycle_descriptor_processing_record(*((s32 *) (((s8 *) var_s1) + 8)));
            func_0020A9F0(var_s0, var_s1);
            var_s1 = *((u8 **) (((s8 *) var_s1) + 0));
          }
          while (var_s1 != ((u8 *) 0));
        }
        *(*((u8 ***) (((s8 *) var_s0) + 4))) = *((u8 **) (((s8 *) var_s0) + 0));
        *((u8 ***) (((s8 *) (*((u8 **) (((s8 *) var_s0) + 0)))) + 4)) = (u8 **) (*((u8 ***) (((s8 *) var_s0) + 4)));
        ((u8 **) (&(*D_004D5500)))[D_00428244] = var_s0;
        D_00428244 += 1;
        if (D_00428244 >= (new_var2 = 0x80))
        {
          D_00428244 = 0;
        }
      }
      var_s0 = *((u8 **) (((s8 *) var_s0) + 0));
    }
    while (new_var = var_s0 != (&(*D_0051DF40)));
  }
}
