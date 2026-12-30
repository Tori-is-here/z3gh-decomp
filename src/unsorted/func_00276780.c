#include "m2c_prelude.h"

typedef void (*TcbCallback)(void *);
void func_00275DE0(void *);
s32 query_render_animation_mask(void *, f32);
extern f32 D_0042803C;
extern void *D_0042839C;
typedef struct RenderOwner { u8 pad[0x1C]; void **render; } RenderOwner;
void func_00276780(void *arg0)
{
  s32 *timer = (s32 *) (((u8 *) arg0) + 0x30);
  RenderOwner *owner;
  s32 mask;
  TcbCallback callback;
  mask = -1;
  owner = *((RenderOwner **) (((s8 *) D_0042839C) + 0x20));
  mask &= query_render_animation_mask(owner->render[*((s32 *) (((s8 *) D_0042839C) + 0x74))], ((f32) (*((s32 *) (((s8 *) D_0042839C) + 0x7C)))) * D_0042803C);
  mask &= query_render_animation_mask(owner->render[*((s32 *) (((s8 *) D_0042839C) + 0x104))], ((f32) (*((s32 *) (((s8 *) D_0042839C) + 0x10C)))) * D_0042803C);
  if (mask == 0xFF)
  {
    *timer = 60;
    *((TcbCallback *) (((s8 *) arg0) + 0x1C)) = func_00275DE0 == 0 ? (TcbCallback)0 : func_00275DE0;
  }
}
