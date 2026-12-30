#include "m2c_prelude.h"

M2C_UNK emit_render_packet_state();
extern M2C_UNK D_00416AE0[];
extern s32 D_00427EA8;
extern s32 D_00427F10;
extern s32 D_00427F14;
extern s32 D_00427F18;
extern s32 D_00427F1C;

void func_001369C0(const void *arg0, const void *arg1)
{
  s32 temp_a1;
  u8 *new_var;
  if ((D_00427F1C == 0) && (D_00427F18 >= 0x40))
  {
    emit_render_packet_state(-1);
  }
  temp_a1 = D_00427EA8 - 0x10;
  /* VU0 macro code */
asm {
lqc2 vf1, 0(arg0)
sqc2 vf1, 0(temp_a1)
}
  if (arg1 != 0)
  {
    {
      u8 *vu_ptr0 = (u8 *) (temp_a1 + 0x10);
      /* VU0 macro code */
asm {
lqc2 vf1, 0(arg1)
sqc2 vf1, 0(vu_ptr0)
}
    }
  }
  new_var = (u8 *) (temp_a1 + 0x20);
  {
    u8 *vu_ptr0 = (u8 *) (&(*D_00416AE0));
    u8 *vu_ptr1 = new_var;
    /* VU0 macro code */
asm {
lqc2 vf1, 0(vu_ptr0)
sqc2 vf1, 0(vu_ptr1)
}
  }
  D_00427EA8 = temp_a1 + 0x30;
  D_00427F10 += 2;
  D_00427F14 += 2;
  D_00427F18 += 1;
}
