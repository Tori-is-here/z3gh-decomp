#include "m2c_prelude.h"

extern M2C_UNK func_00267280[];
extern f32 D_0042803C;
extern u8 *D_00428344;
extern s32 D_00428348;
extern s32 D_0042834C;
extern f32 D_00428350;
extern s32 D_00428354;
extern s32 D_00428358;
extern s32 D_0042835C;

void reset_fade_controller(void)
{
  u8 *task = D_00428344;
  void *callback;
  D_00428348 = 0xA;
  D_0042834C = 0;
  D_00428358 = 0;
  D_0042835C = 0;
  D_00428354 = 0;
  D_00428350 = 0.01f * D_0042803C;
  if (task != 0) {
    callback = (func_00267280 == (void *)0) ? (void *)0 : (void *)func_00267280;
    *(void **)(task + 0x1C) = callback;
  }
}
