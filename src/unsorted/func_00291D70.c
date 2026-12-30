#include "m2c_prelude.h"

s32 func_0031F6A0(s32, s32, s32);
void func_0028DFB0(s32);
extern void func_00294200();
extern s32 D_0040C6B0[];
extern s32 D_004285F8;
extern s32 D_004283EC;
extern s32 D_004283F8;
extern void (*D_00428444)();
extern s32 D_00428448;
extern void func_002928C0();

void func_00291D70(u8 *arg0)
{
  void (*p)();
  do {
    if (!(D_00428448 & 1)) {
      if (func_0031F6A0(D_004283EC, 0, D_0040C6B0[D_00428448 >> 1]) != 0) {
        D_00428448 += 2;
      } else {
        D_00428448 += 1;
        return;
      }
    } else {
      switch (D_004285F8) {
      case 2:
      case 3:
        D_00428448 += 1;
        break;
      default:
        return;
      }
    }
  } while (D_00428448 < 2);
  func_0028DFB0(0x13);
  *(void (**)())(arg0 + 0x1C) = func_00294200 == 0 ? 0 : func_00294200;
  D_004283F8 = 3;
  D_00428444 = func_002928C0;
}
