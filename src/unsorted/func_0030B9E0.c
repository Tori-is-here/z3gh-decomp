#include "m2c_prelude.h"

s32 query_render_animation_mask(s32, f32);
M2C_UNK retire_tcb_record(void *);
extern f32 D_0042803C;
extern void *D_00428554;

void func_0030B9E0(void *arg0)
{
  u8 *new_var[2];
  u8 *base;
  s32 mask;
  base = ((u8 *) arg0) + 0x30;
  mask = -1;
  new_var[1] = *((u8 **) (((u8 *) D_00428554) + 0x30));
  mask &= query_render_animation_mask(*((s32 *) ((*((u8 **) (new_var[1] + 0x1C))) + 0x310)), ((f32) (*(*((s32 **) (((u8 *) arg0) + 0x48))))) * D_0042803C);
  mask &= query_render_animation_mask(*((s32 *) ((*((u8 **) (new_var[1] + 0x1C))) + 0x314)), ((f32) (*(*((s32 **) (base + 0x18))))) * D_0042803C);
  mask &= query_render_animation_mask(*((s32 *) ((*((u8 **) (new_var[1] + 0x1C))) + 0x318)), ((f32) (*(*((s32 **) (base + 0x18))))) * D_0042803C);
  if (mask == 0xFF)
  {
    *((s8 *) (((u8 *) (*((void **) (base + 0x18)))) + 4)) = 1;
    *((s32 *) (*((void **) (base + 0x18)))) = 0;
    retire_tcb_record(arg0);
  }
  new_var[0] = *((void **) (base + 0x18));
  *((s32 *) new_var[0]) = (*((s32 *) new_var[0])) + 1;
}
