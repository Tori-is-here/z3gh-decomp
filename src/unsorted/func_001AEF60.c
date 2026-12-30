#include "m2c_prelude.h"

void func_001B2D60(void);
s32 func_00229CD0(void);
extern void (*D_0041F970[])(void);
extern u8 *g_render_data_base;
extern s32 D_00428164;

#define F(o) (*(f32 *)(g_render_data_base + (o)))

void func_001AEF60(void)
{
  F(0x8950) = F(0x894C);
  F(0x894C) = F(0x894C) + F(0x8930);
  if (!(F(0x894C) <= 1e8f))
  {
    *(s32 *)(g_render_data_base + 0x8950) = 0;
    F(0x894C) = F(0x8930);
  }
  switch (func_00229CD0())
  {
    case 4:
    case 0:
    case 1:
      func_001B2D60();
      break;
    case 3:
      D_0041F970[0]();
      break;
    case 2:
      D_00428164 = 4;
      D_0041F970[0]();
      break;
  }
}
