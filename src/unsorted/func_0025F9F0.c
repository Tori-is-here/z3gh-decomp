#include "m2c_prelude.h"

M2C_UNK func_0025EFC0();
extern void *g_render_data_base;
extern void *D_00543280[0x100];

s32 func_0025F9F0(void *arg0, void *arg1)
{
  s32 temp_s1;
  void **new_var4;
  s8 *new_var3;
  s32 temp_s0;
  unsigned int new_var2;
  void *temp_v1;
  s8 *new_var;
  temp_v1 = *((void **) (((s8 *) arg1) + 0x2C));
  new_var = (s8 *) g_render_data_base;
  temp_s1 = *((s32 *) (((s8 *) temp_v1) + 0));
  temp_s0 = *((s32 *) (((s8 *) temp_v1) + 4));
  func_0025EFC0(*((s32 *) (((s8 *) (*((void **) (new_var + 0x8974)))) + 0x1350)), *((s32 *) (((s8 *) (*((void **) (new_var + 0x8978)))) + 0x1350)));
  new_var3 = (s8 *) D_00543280[0];
  ;
  if (D_00543280[0] != ((void *) 0))
  {
    *((f32 *) (((s8 *) D_00543280[0]) + 0x40)) = (f32) temp_s0;
    *((f32 *) (new_var3 + 0x44)) = (f32) temp_s1;
  }
  temp_v1 = *((void **) (((s8 *) arg1) + 0x2C));
  return 1;
}
