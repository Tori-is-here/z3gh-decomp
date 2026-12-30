#include "m2c_prelude.h"

M2C_UNK move_audio_route_to_order_tail();
extern s32 D_00427E94;
extern s32 D_00427E98;
extern s32 D_00427E9C;

void set_audio_route_enabled(s32 arg0, s32 arg1)
{
  if (arg1 != (*((s8 *) (D_00427E98 + arg0))))
  {
    if (arg1 != 0)
    {
      *((s8 *) (D_00427E94 + D_00427E9C)) = arg0;
      D_00427E9C += 1;
      *((s8 *) (D_00427E98 + arg0)) = arg1;
      return;
    }
    move_audio_route_to_order_tail(arg0);
    *((s8 *) (D_00427E98 + arg0)) = arg1;
    D_00427E9C -= 1;
  }
}
