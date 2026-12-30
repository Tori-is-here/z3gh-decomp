#include "m2c_prelude.h"
s32 func_0031F3C0();
s32 func_0031F580();
void func_0028F070();
void func_0028F570();
extern M2C_UNK D_00422F50[];
extern s32 D_004285F8;
extern s32 D_004285FC;
extern s32 D_004283D8;
extern s32 D_004283EC;
extern s32 D_00586584[];
extern M2C_UNK D_0055EA80[];

void func_0028F380(u8 *arg0)
{
  s32 *temp_a3;
  s32 temp_a2;
  void (*var_v1)();
  void (*var_v1_2)();
  void (*var_v1_3)();
  void (*var_v1_4)();
  switch (D_004285F8) {
    case 2: break;
    case 3: D_004285FC = -5; break;
    default: return;
  }
  temp_a3 = (&D_004283D8) + D_004283EC;
  temp_a2 = *temp_a3;
  if (temp_a2 & 0x8000) {
    var_v1 = &func_0028F570;
    D_004283EC ^= 1;
    var_v1 = &func_0028F570 == 0 ? 0 : &func_0028F570;
    *((void (**)()) (arg0 + 0x1C)) = var_v1;
    if ((&D_004283D8)[D_004283EC] & 0x8000) {
      D_004283EC ^= 1;
    } else {
    if (func_0031F3C0(D_004283EC, 0, 0) != 0) {
      D_004283EC ^= 1;
    } else {
      var_v1_2 = &func_0028F380;
      var_v1_2 = var_v1_2 == 0 ? 0 : var_v1_2;
      *((void (**)()) (arg0 + 0x1C)) = var_v1_2;
    }
    }
    return;
  }
  switch (D_004285FC) {
    case 0:
      if (temp_a2 != 0 && temp_a2 != 1) goto fallback;
    case -1:
      if (D_00586584[D_004283EC * 16] == 0) {
        *temp_a3 = 5;
        goto fallback;
      }
      if (func_0031F580(D_004283EC, 0, D_00422F50, D_0055EA80, 6) != 0) goto fallback;
      (&D_004283D8)[D_004283EC] = 2;
      var_v1_3 = &func_0028F070;
      var_v1_3 = &func_0028F070 == 0 ? 0 : &func_0028F070;
      *((void (**)()) (arg0 + 0x1C)) = var_v1_3;
      return;
    case -2:
      *temp_a3 = 5;
      break;
    case -5:
    default:
      *temp_a3 = 1;
      break;
  }
fallback:
  D_004283EC ^= 1;
  var_v1_4 = &func_0028F570;
  var_v1_4 = &func_0028F570 == 0 ? 0 : &func_0028F570;
  *((void (**)()) (arg0 + 0x1C)) = var_v1_4;
}
