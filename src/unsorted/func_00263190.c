#include "m2c_prelude.h"

s32 func_0020D360();
s32 func_0020D630();
void * func_00211A10();
extern s32 g_render_data_base;

s32 func_00263190(void *arg0, void *arg1)
{
  s32 temp_s1;
  int new_var2;
  s32 temp_s0;
  void *temp_a0;
  void *temp_s2;
  s8 *new_var;
  void *temp_s3;
  void *new_var3;
  temp_a0 = *((void **) (((s8 *) arg1) + 0x2C));
  temp_s1 = *((s32 *) (((s8 *) temp_a0) + 4));
  new_var2 = (*((s32 *) (((s8 *) temp_a0) + 8))) * 4;
  temp_s0 = *((s32 *) (((s8 *) temp_a0) + 0));
  temp_s3 = *((void **) (((s8 *) (new_var2 + g_render_data_base)) + 0x8974));
  new_var = (s8 *) temp_s3;
  new_var = new_var + 0x1350;
  new_var3 = func_00211A10(*((s32 *) (((s8 *) temp_a0) + 0xC)));
  temp_s2 = new_var3;
  *((s32 *) (((s8 *) temp_s2) + 0x88)) = func_0020D630(*((s32 *) new_var), temp_s1, temp_s0);
  *((s32 *) (((s8 *) temp_s2) + 0x20E4)) = func_0020D360(*((s32 *) new_var), temp_s1, temp_s0);
  return 1;
}
