#include "m2c_prelude.h"

void enqueue_dma_transfer();
extern volatile s32 D_00427EF0;
extern volatile u32 D_00427EF8;
extern u8 *D_00427EFC;
extern s16 *volatile D_00427F00;
extern volatile s32 D_00427F0C;
extern volatile s32 D_00427F10;
extern volatile s32 D_00427F14;
extern volatile s32 D_00427F18;

void flush_render_packet_batch(void)
{
  s16 *q;
  u8 *p;
  if (D_00427EF0 != -1)
  {
    if (D_00427EF0 & 1)
    {
      q = D_00427F00;
      *q = D_00427F10;
      p = D_00427EFC;
      *(s8 *)(p + 0xE) = D_00427F14;
      *(s32 *)(p + 0x14) = D_00427F18;
    }
    else
    {
      q = D_00427F00;
      *q = D_00427F10;
      p = D_00427EFC;
      *(s16 *)(p + 0xC) = D_00427F14;
      *(s16 *)(p + 0x10) = D_00427F18 | 0x8000;
    }
    if (D_00427EF8 != 0 && D_00427F0C == 0)
    {
      enqueue_dma_transfer(0, 1, 1, 1, (u64)(D_00427EF8 & 0xFFFFFFF), 0, 0, 0);
    }
    D_00427EF0 = -1;
  }
}
