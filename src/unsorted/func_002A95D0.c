#include "m2c_prelude.h"

void func_002A47A0(s32, s32, s32, float, float);
void func_002A4CE0(s32);
s32 func_002A4EB0(s32);
extern s8 D_004C6F10[];
extern s32 D_0055FEC0[];

s32 func_002A95D0(void *arg0)
{
  s32 p;
  s32 v;
  s32 c = D_004C6F10[0];
  if (c < 0x16) {
    v = c;
  } else if (c < 0x1A) {
    v = c + 5;
  } else {
    v = c + 6;
  }
  p = D_0055FEC0[0];
  if (func_002A4EB0(p) == 0)
    return 3;
  *(s32 *)((s8 *)arg0 + 0x10) = 0;
  func_002A4CE0(p);
  func_002A47A0(p, v, 1, 1.0f, 0.0f);
  return 1;
}
