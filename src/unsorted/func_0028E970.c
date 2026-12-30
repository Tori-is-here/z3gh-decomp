#include "m2c_prelude.h"

s32 func_0031F580(s32, s32, void *, void *, s32);
void func_0028DFB0(s32);
extern u8 D_00422F50[];
extern u8 D_0055EA80[];
extern s32 D_004285F8;
extern s32 D_004285FC;
extern s32 D_004283D8;
extern s32 D_004283EC;
extern s32 D_004283F4;
extern void (*D_00428444)();
extern void func_0028E330();
extern void func_0028E5B0();
extern void func_0028EAE0();
extern void func_00294200();

void func_0028E970(u8 *arg0)
{
  void (*var_v1)();
  void (*var_v1_2)();
  void (*var_v1_3)();
  switch (D_004285F8)
  {
    case 2:
      break;

    case 3:
      D_004285FC = -5;
      break;

    default:
      return;

  }

  switch (D_004285FC)
  {
    case 0:
      if ((&D_004283D8)[D_004283EC] != 0)
    {
      goto fallback;
    }

    case -1:

    case -2:
      if (func_0031F580(D_004283EC, 0, D_00422F50, D_0055EA80, 6) != 0)
    {
      goto fallback;
    }
      (&D_004283D8)[D_004283EC] = 2;
      var_v1 = &func_0028E5B0;
      var_v1 = &func_0028E5B0 == 0 ? 0 : &func_0028E5B0;
      *((void (**)()) (arg0 + 0x1C)) = var_v1;
      return;

    case -5:

    default:
      (&D_004283D8)[D_004283EC] = 1;
      func_0028DFB0(5);
      var_v1_2 = &func_00294200;
      var_v1_2 = (var_v1_2 == 0) ? (0) : (var_v1_2);
      *((void (**)()) (arg0 + 0x1C)) = var_v1_2;
      D_00428444 = &func_0028E330;
      D_004283F4 = 1;
      return;

  }

  fallback:
  var_v1_3 = &func_0028EAE0;

  var_v1_3 = (var_v1_3 == 0) ? (0) : (var_v1_3);
  *((void (**)()) (arg0 + 0x1C)) = var_v1_3;
}
