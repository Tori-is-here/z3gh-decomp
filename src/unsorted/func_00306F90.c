#include "m2c_prelude.h"

M2C_UNK func_0020B650();
M2C_UNK func_002895D0();
M2C_UNK func_00289610();
M2C_UNK func_002898F0();
extern f32 D_0042803C;
extern u8 *D_00428554;
extern u16 D_0058664E[];
extern u16 D_00586706[];
extern s32 D_00495568[];
extern void func_00306F10();

void func_00306F90(u8 *arg0)
{
  M2C_UNK *var_v1;
  int new_var2;
  u8 *new_var3;
  u8 *new_var5;
  int new_var4;
  int new_var6[2];
  u8 *temp_s0;
  u8 *temp_s1;
  unsigned short new_var7;
  u32 *new_var;
  new_var5 = arg0 + 0x30;
  temp_s1 = new_var5;
  *((s32 *) (((s8 *) arg0) + 0x38)) = (s32) ((*((s32 *) (((s8 *) arg0) + 0x38))) + 1);
  new_var3 = D_00428554;
  temp_s0 = ((u8 *) (*((s32 *) (((s8 *) new_var3) + 0x40)))) + 0x30;
  *((s32 *) (((s8 *) new_var3) + 0x294)) = (s32) ((*((s32 *) (((s8 *) new_var3) + 0x294))) + 1);
  func_002898F0(new_var3);
  func_0020B650(*((s32 *) (((s8 *) temp_s0) + 8)));
  if ((((*D_0058664E) | (new_var6[1] = *D_00586706)) & 0x4008) || (!((((f32) (*((s32 *) (((s8 *) temp_s1) + 8)))) * D_0042803C) <= 120.0f)))
  {
    *((s32 *) (((s8 *) temp_s0) + 0)) = (s32) ((*((s32 *) (((s8 *) temp_s0) + 0))) + 1);
    *((s32 *) (((s8 *) temp_s1) + 8)) = 0;
    new_var2 = *((u32 *) (((s8 *) D_00428554) + 0x58));
    func_00289610((*D_00495568) + new_var2);
    new_var4 = *(new_var = (u32 *) (((s8 *) D_00428554) + (new_var6[0] = 0x58)));
    new_var7 = ((u16) ((*new_var) & 0xFF)) >> 0x1F;
    func_002895D0((new_var4 / 100) + new_var7);
    var_v1 = (M2C_UNK *) (&func_00306F10);
    if ((&func_00306F10) == ((u8 *) 0)) var_v1 = 0;
    else var_v1 = (u8 *) (&func_00306F10);
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
}
