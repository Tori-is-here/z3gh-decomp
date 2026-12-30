#include "m2c_prelude.h"

void prepare_dual_context_records(u32);
extern volatile u32 D_0042794C;
extern volatile u32 D_00427954;
extern volatile s32 D_00427958;
extern volatile u32 D_0042795C;
extern volatile u32 D_00427960;
extern volatile u32 D_00427964;
extern volatile s32 D_00427968;
extern volatile s32 D_0042796C;
extern s32 D_0042800C;

void func_00146B40(s32 context_selector, u32 start, s32 length)
{
  u32 available;
  int automatic_length;
  u32 limit;
  if (context_selector == 0)
  {
    const u32 automatic_start = (u32)-1;
    if (start == automatic_start)
    {
      D_0042795C = D_00427964;
    }
    else
    {
      D_0042795C = start;
    }
    automatic_length = -1;
    if (length == automatic_length)
    {
      D_00427954 = D_0042794C;
    }
    else
    {
      D_00427954 = length;
    }
  }
  else
  {
    
    if (start == (u32)-1)
    {
      D_00427960 = D_0042795C + D_00427954;
    }
    else
    {
      D_00427960 = start;
    }
    if (length == (-1))
    {
      start = D_00427960;
      available = 0x3FC0;
      available -= D_0042796C;
      limit = available - D_00427968;
      if (start < ((u32) limit))
      {
        available = 0x3FC0;
        available -= D_0042796C;
        available -= D_00427968;
        D_00427958 = available - D_00427960;
        D_0042800C = -1;
      }
      else
      {
        available = 0x3FC0;
        available -= D_0042796C;
        available -= D_00427968;
        D_00427954 = available - D_0042795C;
        D_00427958 = 0;
        D_00427960 = D_0042795C;
        D_0042800C = 0;
      }
    }
    else
    {
      D_00427958 = length;
    }
  }
  prepare_dual_context_records((u32)context_selector);
}
