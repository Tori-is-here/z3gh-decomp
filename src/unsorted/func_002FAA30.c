#include "m2c_prelude.h"

M2C_UNK func_00145040();
void func_00145200(s32 a0, s32 a1, f32 f);
M2C_UNK func_002F88C0();
extern f32 D_004960D0[];
extern void func_002F9890();

void func_002FAA30(u8 *arg0)
{
  u8 *s0 = *((u8 **) (arg0 + 0x30));
  func_00145200(0, 0, D_004960D0[0]);
  if (!(D_004960D0[0] <= 0.0f))
  {
    func_00145040(0, 0, 0x16, 0);
  }
  func_002F88C0(s0);
  *((s32 *) (s0 + 0x1C)) = 0x42700000;
  *((s16 *) (s0 + 0)) = 5;
  *((s16 *) (s0 + 4)) = 5;
  *((void **) (arg0 + 0x1C)) = (func_002F9890 == 0) ? 0 : (void *) func_002F9890;
}
