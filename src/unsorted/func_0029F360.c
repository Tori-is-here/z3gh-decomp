#include "m2c_prelude.h"

M2C_UNK func_002976D0();
M2C_UNK func_002A1450();
s32 func_002B0170();
M2C_UNK func_002BD930();
M2C_UNK func_002C7EB0();
s32 create_character_resource_context();
s32 queue_file_read_by_id();
M2C_UNK release_character_resource_context();
M2C_UNK set_render_source_vector();
typedef struct { s128 value; } Vector;
extern Vector D_0040CE10[];
extern s32 D_0040C9F0[][5];
extern s32 D_0040CCF0[];
extern s32 D_0055EC10[];
extern s32 D_0055EC14[];
extern s32 D_0055EC18[];
extern s32 D_0055EC1C[];
extern s32 D_0055EC20[];
extern s32 D_0055EC24[];
extern s32 D_0055EC28[];
extern s32 D_0055EC2C[];
extern s32 D_0055EC30[];
extern s32 D_0055EC34[];
extern u8 *D_0055ECC4[];
extern s32 D_0055ECC8[];

void func_0029F360(void)
{
  s8 *new_var;
  Vector *vector;
  Vector sp20;
  s8 temp_a3;
  s32 var_s0;
  u8 *temp_s0;
  vector = D_0040CE10;
  sp20 = *vector;
  set_render_source_vector(&sp20);
  temp_s0 = *D_0055ECC4;
  if ((*D_0055ECC8) != 0)
  {
    release_character_resource_context(*D_0055ECC8);
  }

  new_var = (s8 *) temp_s0;
  *D_0055ECC8 = create_character_resource_context(func_002B0170(*((s8 *) (new_var + 0x11E1))), *(new_var + 0x11E2), *((s8 *) (new_var + 0x11E3)), 3, 1);
  *D_0055EC28 = queue_file_read_by_id(D_0040CCF0[*((s8 *) (new_var + 0x11E1))], 0, 1);
  func_002C7EB0(*((s8 *) (new_var + 0x11E1)), *((s8 *) (new_var + 0x11E2)), 1);
  func_002BD930();
  *D_0055EC10 = queue_file_read_by_id(0x107AF, 0, 1);
  *D_0055EC14 = queue_file_read_by_id(0x107B0, 0, 1);
  var_s0 = *((s8 *) (((s8 *) *D_0055ECC4) + 0x11E3));
  if ((*((s8 *) (((s8 *) *D_0055ECC4) + 0x11E2))) >= 3)
  {
    var_s0 = 4;
  }
  *D_0055EC20 = queue_file_read_by_id(0xF0B, 0, 1);
  temp_a3 = *((s8 *) (((s8 *) *D_0055ECC4) + 0x11E1));
  *D_0055EC24 = queue_file_read_by_id(D_0040C9F0[temp_a3][var_s0], 0, 1, temp_a3);
  *D_0055EC18 = queue_file_read_by_id(((*((s8 *) (((s8 *) *D_0055ECC4) + 0x11E6))) * 2) + 0xF0D, 0, 1);
  *D_0055EC1C = queue_file_read_by_id(((*((s8 *) (((s8 *) *D_0055ECC4) + 0x11E6))) * 2) + 0xF0E, 0, 1);
  func_002A1450(*((s8 *) (((s8 *) *D_0055ECC4) + 0x11E0)));
  func_002976D0(*((s8 *) (((s8 *) *D_0055ECC4) + 0x11E0)));
  *D_0055EC2C = queue_file_read_by_id(0x10A8E, 0, 1);
  *D_0055EC30 = queue_file_read_by_id(0x10A8D, 0, 1);
  *D_0055EC34 = queue_file_read_by_id(0x10A8F, 0, 1);
}
