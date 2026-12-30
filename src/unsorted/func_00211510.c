#include "m2c_prelude.h"

extern u8 D_0051E750[];

void func_00211510(s32 arg0, f32 fparg0)
{
  u8 *temp_v1;
  temp_v1 = D_0051E750 + (arg0 * 0x2140);
  *((f32 *) (temp_v1 + 0x2104)) = fparg0 - (*((f32 *) (temp_v1 + 0x2110)));
}
