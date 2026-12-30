#include "m2c_prelude.h"

void func_001AA3A0(s32, f32 *);

s32 func_001CDFF0(void *arg0, void *arg1)
{
  f32 buf[6];
  f32 *src = *(f32 **)((s8 *)arg1 + 0x2C);
  f32 a = src[0], b = src[1], c = src[2], d = src[3], e = src[4];
  buf[0] = e;
  buf[3] = 1.0f;
  buf[1] = d;
  buf[2] = c;
  buf[4] = b;
  buf[5] = a;
  func_001AA3A0(2, buf);
  return 1;
}
