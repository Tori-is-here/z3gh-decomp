#include "m2c_prelude.h"

extern u8 D_0051E750[];

void func_00211540(s32 arg0, f32 fparg0)
{
  void *temp_v1;
  temp_v1 = (D_0051E750) + (arg0 * 0x2140);
  *((f32 *) (((s8 *) temp_v1) + 0x20F0)) = (f32) (fparg0 - (*((f32 *) (((s8 *) temp_v1) + 0x20FC))));
}
