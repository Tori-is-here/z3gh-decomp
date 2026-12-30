#include "m2c_prelude.h"

extern void func_002895F0(s32, s32);
extern void func_00289640(s32);
extern void request_audio_resource_on_route(s32, s32, s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
extern f32 D_0042803C;
extern u8 *D_00428554;
extern s32 D_00495568[];
extern f32 D_004960D4[];
extern void func_003061E0();
extern void func_00306530();
extern void func_00307130();

typedef struct { u8 pad0[0x1C]; void *cb; } Obj;
typedef struct { u8 pad0[0x40]; Obj *obj; u8 pad44[8]; s32 mode; } Ctx;

void func_00307660(u8 *arg0)
{
  Ctx *ctx;
  Obj *o;
  void (*cb)();
  u8 *new_var2;
  s32 *timer;
  u8 *obj = *((u8 **) (D_00428554 + 0x40));
  u8 *new_var;
  u8 *new_var3;
  *((s32 *) (obj + 0x30)) += 1;
  new_var = obj + 0x30;
  if (!((((f32) (*((s32 *) new_var))) * D_0042803C) <= 120.0f))
  {
    timer = (s32 *) new_var;
    func_002895F0(*D_00495568, *D_00495568);
    func_00289640(0);
    *timer = 0;
    new_var3 = (u8 *) func_00307130;
    *((void **) (arg0 + 0x1C)) = (new_var3 == 0) ? 0 : new_var3;
    ctx = (Ctx *) D_00428554;
    if (ctx->mode)
    {
      o = ctx->obj;
      cb = func_00306530;
      o->cb = (cb == 0) ? 0 : cb;
    }
    else
    {
      o = ctx->obj;
      cb = func_003061E0;
      o->cb = (cb == 0) ? 0 : cb;
    }
    if ((*((s32 *) (D_00428554 + 0x4C))) == 2)
    {
      set_audio_route_gain(0, D_004960D4[0]);
      set_audio_route_state(0, 0);
      request_audio_resource_on_route(0, 0x211BA, 0);
      return;
    }
    set_audio_route_gain(0, D_004960D4[0]);
    set_audio_route_state(0, 0);
    request_audio_resource_on_route(0, 0x211B9, 0);
  }
}
