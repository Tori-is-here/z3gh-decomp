#include "m2c_prelude.h"

typedef struct { float x, y, z, w; } V4;
u8 *func_0020FD20(s32);
u8 *func_00217720(s16, s32);
void memcpy_001256A0(void *, void *, s32);
extern void func_00214A10();
extern void func_00211CB0();
extern void func_00213BA0();

void func_002601A0(u8 *arg0)
{
  s32 id;
  u8 *p;
  id = *((s32 *) ((*((u8 **) (arg0 + 8))) + 0x1350));
  p = func_0020FD20(*((s32 *) arg0));
  p += 0x10;
  /* VU0 macro code */ asm { sqc2 vf0, 0(p) }
  p = func_00217720(id, 0x80);
  if (p != 0)
  {
    *((void **) (p + 8)) = func_00213BA0;
    *((s32 *) (p + 0xC)) = 0;
    *((f32 *) (p + 0x18)) = *((f32 *) (arg0 + 0x20));
    p = func_00217720(id, 0x100);
    if (p != 0)
    {
      *((void **) (p + 8)) = func_00211CB0;
      *((void **) (p + 0xC)) = func_00214A10;
      *((f32 *) (p + 0x18)) = *((f32 *) (arg0 + 0x20));
      memcpy_001256A0(p + 0x20, arg0, 0x58);
    }
  }
}
