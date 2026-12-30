#include "m2c_prelude.h"

s32 rand_001274D8();
extern void *D_00428344;
extern s32 D_00428348;
extern s32 D_00428358;
extern s32 D_0042835C;
extern void fade_increment_tick();

void begin_fade_increment_with_callbacks(s32 arg0, s32 arg1, s32 arg2)
{
  s32 var_a0;
  void *callback;
  u8 *task;
  var_a0 = arg0;
  if (var_a0 == 0xB)
  {
    var_a0 = (rand_001274D8() & 7) + 1;
  }
  if (var_a0 != (-1))
  {
    D_00428348 = var_a0;
  }
  D_00428358 = arg1;
  if (arg2 != 0)
  {
    D_0042835C = arg2;
  }
  task = D_00428344;
  callback = (&fade_increment_tick == (void *)0) ? (void *)0 : (void *)&fade_increment_tick;
  *(void **)(task + 0x1C) = callback;
}
