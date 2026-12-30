#include "m2c_prelude.h"

extern void emit_render_packet_state(s32);
extern const u128 D_00416AE0;
extern u8 *D_00427EA8;
extern s32 D_00427F10;
extern s32 D_00427F14;
extern s32 D_00427F18;
extern f32 D_00434710[];
extern f32 D_00434714[];

void func_00136CE0(const void *source_header, const f32 *xy)
{
  u8 *packet;
  if (D_00427F18 >= 0x20) {
    emit_render_packet_state(-1);
  }
  packet = D_00427EA8 - 0x10;
  {
    const void *header = source_header;
    /* VU0 macro code */
    asm volatile {
      lqc2 vf1, 0(header)
      sqc2 vf1, 0(packet)
    }
  }
  *(f32 *)(packet + 0x10) = xy[0] * D_00434710[0];
  *(f32 *)(packet + 0x14) = xy[1] * D_00434714[0];
  *(f32 *)(packet + 0x18) = 0.0f;
  *(f32 *)(packet + 0x1C) = 0.0f;
  {
    u8 *trailer = packet + 0x20;
    const void *template_quad = &D_00416AE0;
    /* VU0 macro code */
    asm {
      lqc2 vf1, 0(template_quad)
      sqc2 vf1, 0(trailer)
    }
  }
  D_00427EA8 = packet + 0x30;
  D_00427F10 += 2;
  D_00427F14 += 2;
  D_00427F18 += 1;
}
