#include "m2c_prelude.h"

void reset_render_packet_state(void);
extern void func_0013A0C0();
extern volatile s32 D_00427EA0;
extern volatile s32 D_00427EA4;
extern s32 D_00427EA8;
extern s32 D_00427EAC;
extern s32 D_00434720[];
extern void *D_0043472C[4];

void initialize_render_packet_arena(s32 arg0, s32 arg1)
{
  s32 i;
  D_00427EA0 = arg0 | 0x30000000;
  D_00427EA8 = D_00427EA0;
  D_00427EA4 = D_00427EA0 + arg1;
  D_00427EAC = D_00427EA4;
  for (i = 0; i < 10; i++)
  {
    D_00434720[i] = 0;
  }
  D_0043472C[0] = func_0013A0C0;
  reset_render_packet_state();
}
