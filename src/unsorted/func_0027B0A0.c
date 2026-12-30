#include "m2c_prelude.h"

s32 func_00271500(void);
void func_002716E0(void);
void func_00278AC0(void);
s32 query_render_animation_mask(s32, f32);
void request_audio_resource_on_route(s32, s32, s32);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(s32, s32);
extern f32 D_0042803C;
extern u8 *D_004283A8;
extern f32 D_004960D4[];
extern void func_0027AFD0();

void func_0027B0A0(u8 *arg0)
{
  u8 *state;
  u8 *render;
  s32 mask;
  void (*callback)();
  state = arg0 + 0x30;
  *((s32 *) (D_004283A8 + 0x1DC)) += 1;
  *((s32 *) (D_004283A8 + 0x20C)) += 1;
  *((s32 *) (D_004283A8 + 0x23C)) += 1;
  *((s32 *) (D_004283A8 + 0x26C)) += 1;
  *((s32 *) (D_004283A8 + 0x29C)) += 1;
  *((s32 *) (D_004283A8 + 0x2CC)) += 1;
  *((s32 *) (D_004283A8 + 0x3BC)) += 1;
  func_00278AC0();
  mask = -1;
  render = *((u8 **) (D_004283A8 + 0x28));
  mask &= query_render_animation_mask((*((s32 **) (render + 0x1C)))[*((s32 *) (D_004283A8 + 0x1D4))], ((f32) (*((s32 *) (D_004283A8 + 0x1DC)))) * D_0042803C);
  mask &= query_render_animation_mask((*((s32 **) (render + 0x1C)))[*((s32 *) (D_004283A8 + 0x234))], ((f32) (*((s32 *) (D_004283A8 + 0x23C)))) * D_0042803C);
  if (mask == 0xFF)
  {
    if (func_00271500() != 0)
    {
      callback = &func_0027AFD0;
      *((s32 *) state) = 0;
      if ((&func_0027AFD0) == ((void *) 0))
      {
        callback = (void *) 0;
      }
      else
      {
        callback = &func_0027AFD0;
      }
      *((void (**)()) (arg0 + 0x1C)) = callback;
      set_audio_route_gain(1, *D_004960D4);
      set_audio_route_state(1, 0);
      request_audio_resource_on_route(1, 0x210E0, 0);
    }
    else
    {
      func_002716E0();
      *((void (**)()) (arg0 + 0x1C)) = (void *) 0;
    }
  }
}
