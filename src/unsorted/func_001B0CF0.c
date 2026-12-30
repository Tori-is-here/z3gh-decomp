#include "m2c_prelude.h"

s32 func_001ADEE0();
M2C_UNK dispatch_character_action_callback();
M2C_UNK reset_character_audio_resource_requests();
extern u8 *D_00428160;

void func_001B0CF0(void)
{
  u8 *new_var5;
  s8 *new_var;
  int new_var2;
  s32 new_var3;
  s32 new_var4;
  new_var = (s8 *) D_00428160;
  *((f32 *) (((s8 *) D_00428160) + 0x8950)) = (f32) (*((f32 *) (((s8 *) D_00428160) + 0x894C)));
  new_var2 = 0x894C;
  new_var = D_00428160;
  *((f32 *) (new_var + new_var2)) += *((f32 *) (((s8 *) D_00428160) + 0x8930));
  if (!((*((f32 *) (((s8 *) D_00428160) + new_var2))) <= 1e8f))
  {
    *((f32 *) (((s8 *) D_00428160) + 0x8950)) = 0.0f;
    *((f32 *) (((s8 *) D_00428160) + new_var2)) = (f32) (*((f32 *) (((s8 *) D_00428160) + 0x8930)));
  }
  if (func_001ADEE0() != 0)
  {
    dispatch_character_action_callback(4, 0);
    reset_character_audio_resource_requests(0);
    new_var3 = 0x3CCCCCCD;
    new_var5 = D_00428160;
    new_var4 = 0x3F800000;
    *((s32 *) (((s8 *) new_var5) + 0x8960)) = new_var4;
    *((s32 *) (((s8 *) new_var5) + 0x8964)) = new_var3;
  }
}
