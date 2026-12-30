#include "m2c_prelude.h"

M2C_UNK emit_render_packet_state();
extern M2C_UNK D_00416AE0[];
extern s32 D_00427EA8;
extern s32 D_00427F10;
extern s32 D_00427F14;
extern s32 D_00427F18;
extern s32 D_00427F1C;

void func_001368D0(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
  s32 temp_a1;
  if ((D_00427F1C == 0) && (D_00427F18 >= 0x60))
  {
    emit_render_packet_state(-1);
  }
  temp_a1 = D_00427EA8 - 0x10;
  {
    u8 *vu_ptr0 = (u8 *) (temp_a1 + 0x20);
    /* VU0 macro code */
asm {
lqc2 vf1, 0(arg0)
sqc2 vf1, 0(temp_a1)
}
  }
  {
    u8 *vu_ptr0 = (u8 *) (temp_a1 + 0x10);
    /* VU0 macro code */
asm {
lqc2 vf1, 0(arg1)
sqc2 vf1, 0(vu_ptr0)
}
  }
  {
    u8 *vu_ptr0 = (u8 *) (temp_a1 + 0x20);
    /* VU0 macro code */
asm {
lqc2 vf1, 0(arg2)
sqc2 vf1, 0(vu_ptr0)
}
  }
  {
    u8 *vu_ptr0 = (u8 *) (temp_a1 + 0x30);
    /* VU0 macro code */
asm {
lqc2 vf1, 0(arg3)
sqc2 vf1, 0(vu_ptr0)
}
  }
  {
    u8 *vu_ptr1 = (u8 *) (temp_a1 + 0x40);
    u8 *vu_ptr0 = (u8 *) (&(*D_00416AE0));
    /* VU0 macro code */
asm {
lqc2 vf1, 0(vu_ptr0)
sqc2 vf1, 0(vu_ptr1)
}
  }
  D_00427EA8 = temp_a1 + 0x50;
  D_00427F10 += 4;
  D_00427F14 += 4;
  D_00427F18 += 2;
}
