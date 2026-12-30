#include "m2c_prelude.h"

extern u8 *D_00427EA8;
extern s32 D_00427F10;
extern s32 D_00427F14;
extern s32 D_00427F18;

void append_render_packet_record(s32 arg0, s32 arg1)
{
  u8 *base;
  base = D_00427EA8;
  *((s32 *) (base + 0)) = arg0;
  *((s64 *) (base + 8)) = 0x3D;
  *((s8 *) (base + 0x17)) = (s8) (0xFF - arg1);
  *((s64 *) (base + 0x18)) = 0xA;
  D_00427EA8 = base + 0x20;
  D_00427F10 += 2;
  D_00427F14 += 2;
  D_00427F18 += 2;
}
