#include "m2c_prelude.h"
extern void memset_00125858(u8 *destination, s32 value, s32 count);
extern u8 *D_004283A8;
void func_00277ED0(void)
{
  s32 i;
  s32 n;
  s32 j;
  s32 offset;
  u8 *base;
  u8 *p;
  u8 *q, *cursor;
  memset_00125858(D_004283A8 + 0x1BC, 0, 0x18);
  p = 0;
  base = D_004283A8 + 0x7C;
  if ((*((s32 *) (D_004283A8 + 0x60))) != 0)
  {
    i = 0;
    if (0 < (*((s32 *) (D_004283A8 + 0x6C))))
    {
      q = base;
      loop_first:
      if (((*((s32 *) (D_004283A8 + 0x60))) - 1) == (*((s16 *) (q + 12))))
      {
        if ((*((s32 *) (D_004283A8 + 0x64))) > 0)
        {
          p = base + (((i + (*((s32 *) (D_004283A8 + 0x64)))) - 1) * 20);
        }
        else
        {
          p = base + ((i + (*((s32 *) (D_004283A8 + 0x64)))) * 20);
        }
        goto selected;
      }

      i++;
      q += 20;
      if (i >= (*((s32 *) (D_004283A8 + 0x6C))))
      {
      }
      else
      {
        goto loop_first;
      }
    }
  }
  else
  {
    if ((*((s32 *) (D_004283A8 + 0x64))) > 0)
    {
      p = base + (((*((s32 *) (D_004283A8 + 0x64))) - 1) * 20);
    }
    else
    {
      p = base + ((*((s32 *) (D_004283A8 + 0x64))) * 20);
    }
  }
  selected:
  *((u8 **) (D_004283A8 + 0x1BC)) = p;

  n = (*((s32 *) (D_004283A8 + 0x6C))) - (((u32)p - (u32)(D_004283A8 + 0x7C)) / 20);
  if ((*((s32 *) (D_004283A8 + 0x64))) > 0)
  {
    cursor = (u8 *)((u32)p + 20);
  }
  else
  {
    cursor = p;
  }
  j = 1;
  offset = 4;
  loop_second:
  if (n < j)
  {
    goto clear_rest;
  }

  if ((*((s32 *) (D_004283A8 + 0x60))) == 0)
  {
    *((u8 **) ((D_004283A8 + offset) + 0x1BC)) = cursor;
  }
  else
  {
    if (((*((s32 *) (D_004283A8 + 0x60))) - 1) != (*((s16 *) (cursor + 12))))
    {
      goto clear_rest;
    }
    *((u8 **) ((D_004283A8 + offset) + 0x1BC)) = cursor;
  }
  j++;
  cursor += 20;
  offset += 4;
  if (j >= 6)
  {
  }
  else
  {
    goto loop_second;
  }
  clear_rest:
  for (; j < 6; j++)
  {
    *((s32 *) ((D_004283A8 + (j * 4)) + 0x1BC)) = 0;
  }


}
