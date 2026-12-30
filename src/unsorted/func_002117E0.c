#include "m2c_prelude.h"

extern u8 D_0051E750[];

void func_002117E0(s32 arg0, f32 fparg0, f32 fparg1)
{
  void *temp_v1;
  temp_v1 = D_0051E750 + ((arg0 * 133) << 6);
  *((f32 *) (((s8 *) temp_v1) + 0x2118)) = fparg0;
  *((f32 *) (((s8 *) temp_v1) + 0x211C)) = fparg1;
}
