#include "m2c_prelude.h"

#include "selection_menu_task.h"
extern f32 D_0042803C;
extern void func_00269580();

void func_00269660(void *arg0)
{
  s8 *s0;
  f32 f;
  void *v;
  v = 0;
  s0 = *((s8 **) (((s8 *) arg0) + 0x34));
  func_00268E50((SelectionMenuState *)s0);
  f = (*((f32 *) (s0 + 0x4C))) - D_0042803C;
  *((f32 *) (s0 + 0x4C)) = f;
  if (f <= 0.0f)
  {
    v = func_00269580;
    *((u16 *) (s0 + 0x48)) |= 0x100;
    *((f32 *) (s0 + 0x4C)) = 45.0f;
    *((void (**)()) (((s8 *) arg0) + 0x1C)) = func_00269580 == 0 ? 0 : func_00269580;
  }
}
