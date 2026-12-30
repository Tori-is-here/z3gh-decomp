#include "m2c_prelude.h"

void func_00131FA0(s32, s32);
void func_00132000(s32, s32);
void func_00132060(s32, s32);
void func_00130630(s32, s32, s32, s32);
void func_00130A00(s32, s32, s32);
void FlushCache_0010A4E0(s32);
s32 allocate_pool_block(s32, s32, void *, s32);
void queue_from_spr_dma_transfer(s32, s32, s32, s32);
void queue_to_spr_dma_transfer(s32, s32, s32, s32);
void release_pool_block(s32);
extern s32 D_00416AF0[];
extern s32 D_00428094;
extern s32 D_00428098;
extern s8 D_004280CC;
extern s32 D_004280EC;
extern s32 D_004280F0;

void func_00131DF0(void)
{
  s32 block;
  s32 cur;
  s32 remain;
  s32 chunk;
  void (*func)(s32, s32);

  block = allocate_pool_block(D_004280EC * 4, 0, D_00416AF0, 0x704);
  FlushCache_0010A4E0(0);
  func_00130630(block, 0, 0, 1);
  cur = block;
  remain = D_004280F0;
  switch (D_004280CC)
  {
    case 0:
      func = func_00132060;
      break;
    case 1:
      remain = (D_00428094 * D_00428098) * 3;
      func = func_00132000;
      break;
    case 2:
    case 10:
      func = func_00131FA0;
      break;
  }
  chunk = 0x1E00;
loop:
  {
    queue_to_spr_dma_transfer(0, cur, chunk >> 4, 1);
    func(0, chunk);
    queue_from_spr_dma_transfer(cur, 0x2000, (s32)chunk >> 4, 1);
    cur += chunk & ~0xF;
    remain -= chunk;
    if (remain > 0)
    {
      if (remain < chunk)
        chunk = remain;
      goto loop;
    }
  }
  func_00130A00(block, 0, 0);
  release_pool_block(block);
}
