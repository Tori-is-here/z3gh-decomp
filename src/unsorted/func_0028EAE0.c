#include "m2c_prelude.h"

s32 func_0031F3C0();
M2C_UNK func_0028DFB0();
extern M2C_UNK func_00294200[];
extern s32 D_004283EC;
extern void (*D_00428444)();
extern void func_0028E970();

void func_0028EAE0(u8 *arg0)
{
  M2C_UNK *var_v1;
  if (func_0031F3C0(D_004283EC, 0, 0) == 0)
  {
    func_0028DFB0(0x20);
    var_v1 = &(*func_00294200);
    *((M2C_UNK **)(arg0 + 0x1c)) = var_v1 == 0 ? 0 : var_v1;
    D_00428444 = &func_0028E970;
  }
}
