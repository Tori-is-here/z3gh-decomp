#include "m2c_prelude.h"

s32 query_render_animation_mask(s32, f32);
void retire_tcb_record(void *);
extern f32 D_0042803C;
extern void *D_00428554;

void func_0030B700(void *arg0)
{
  void *base = ((u8 *) arg0) + 0x30;
  s32 mask;
  void *p;
  mask = -1;
  mask &= query_render_animation_mask(*(s32 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)D_00428554 + 0x30) + 0x1C) + 0x2A8), 0.5f * (((f32) (*(*((s32 **) (((u8 *) arg0) + 0x48))))) * D_0042803C));
  if (mask == 0xFF)
  {
    *((s8 *) (((u8 *) (*((void **) (((u8 *) base) + 0x18)))) + 4)) = 4;
    *(*((s32 **) (((u8 *) base) + 0x18))) = 0;
    retire_tcb_record(arg0);
  }
  p = *((void **) (((u8 *) base) + 0x18));
  *((s32 *) p) += 1;
}
