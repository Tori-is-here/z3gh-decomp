#include "m2c_prelude.h"

M2C_UNK func_0029EF00();
M2C_UNK func_002AF560();
s32 func_002AF7C0();
s32 queue_file_read_by_id();
s32 register_tcb();
extern M2C_UNK func_002AA780[];
extern s32 D_00427CBC;
extern u8 *D_00428480;
extern void func_002AE1B0();
extern M2C_UNK D_00426190[];

s32 func_002AA7A0(u8 *arg0)
{
  s32 temp_s0;
  s32 temp_s2;
  s8 *new_var;
  s32 temp_s4;
  s32 temp_s3;
  u8 *temp_s3_2;
  temp_s2 = D_00427CBC;
  temp_s0 = *(*((s32 **) (((s8 *) arg0) + 0)));
  temp_s2 = D_00427CBC;
  if (((temp_s0 && temp_s0) && temp_s0) != 0)
  {
  }
  temp_s4 = (temp_s2 >> 0x10) & 0xFFFF;
  temp_s3 = func_002AF7C0(temp_s4);
  if (temp_s4 != 0xBB8)
  {
    func_0029EF00(temp_s2, temp_s2 | 0x8000);
  }
  func_002AF560();
  temp_s3_2 = D_00428480;
  *((s32 *) (((s8 *) temp_s3_2) + 0x18)) = queue_file_read_by_id(temp_s3, 0, 1);
  *((s32 *) (((s8 *) temp_s3_2) + 0x14)) = temp_s2;
  *((s32 *) (((s8 *) temp_s3_2) + 0xC)) = 0;
  *((s32 *) (((s8 *) temp_s3_2) + 8)) = register_tcb(&func_002AE1B0, 0, 0x2000, 0x4000, 0, &D_00426190);
  new_var = (s8 *) D_00428480;
  D_00427CBC = -1;
  *((s32 *) (new_var + 0)) = temp_s0;
  *((s32 *) (new_var + 0x10)) = 1;
  *((s32 *) (new_var + 0x3C)) = 0;
  *((M2C_UNK **) (((s8 *) arg0) + 0x10)) = &(*func_002AA780);
  return (!((*((s32 *) (((s8 *) D_00428480) + 0xC))) & 2)) ? (3) : (1);
}
