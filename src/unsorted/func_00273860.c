#include "m2c_prelude.h"

void func_00273930(void);
void func_00273770(void);
void func_00273480(void);
s32 query_render_animation_mask(s32, f32);
extern f32 D_0042803C;
extern void *D_00428398;

typedef struct RenderOwner {
    u8 pad[0x1C];
    s32 *render;
} RenderOwner;

void func_00273860(void *arg0)
{
  s32 mask;
  void (*callback)(void);
  RenderOwner *owner;
  func_00273770();
  func_00273480();
  mask = -1;
  owner = *((RenderOwner **) (((s8 *) D_00428398) + 0x14));
  mask &= query_render_animation_mask(owner->render[*((s32 *) (((s8 *) D_00428398) + 0x70))], ((f32) (*((s32 *) (((s8 *) D_00428398) + 0x78)))) * D_0042803C);
  mask &= query_render_animation_mask(owner->render[*((s32 *) (((s8 *) D_00428398) + 0xa0))], ((f32) (*((s32 *) (((s8 *) D_00428398) + 0xa8)))) * D_0042803C);
  if (mask == 0xFF)
  {
    callback = func_00273930;
    *(void (**)(void))((u8 *)arg0 + 0x1C) = callback == 0 ? 0 : callback;
  }
}
