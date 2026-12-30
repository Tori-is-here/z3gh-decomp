#include "m2c_prelude.h"

M2C_UNK emit_render_packet_state();
extern u8 D_00416AE0[];
extern s32 D_00427EA8;
extern s32 D_00427F10;
extern s32 D_00427F14;
extern s32 D_00427F18;
extern s32 D_00427F1C;

void func_00136DC0(u8 *arg0, u8 *arg1)
{
  u8 *p;
  if ((D_00427F1C == 0) && (D_00427F18 >= 0x60))
  {
    emit_render_packet_state(-1);
  }
  p = (u8 *)(D_00427EA8 - 0x10);
  {
    /* VU0 macro code */
asm {
lqc2 vf1, 0(arg0)
sqc2 vf1, 0(p)
}
  }
  {
    u8 *vu_ptr0 = p + 0x10;
    /* VU0 macro code */
asm {
lqc2 vf1, 0(arg1)
sqc2 vf1, 0(vu_ptr0)
}
  }
  {
    u8 *vu_ptr2 = p + 0x20;
    u8 *vu_ptr1 = D_00416AE0;
    /* VU0 macro code */
asm {
lqc2 vf1, 0(vu_ptr1)
sqc2 vf1, 0(vu_ptr2)
}
  }
  D_00427EA8 = (s32)(p + 0x30);
  D_00427F10 += 2;
  D_00427F14 += 2;
  D_00427F18 += 2;
}
