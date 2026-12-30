#include "m2c_prelude.h"

M2C_UNK memset_00125858();
extern u8 *g_render_data_base;
extern u8 D_00586640[];

void func_001AE020(void)
{
  u8 *base;
  int i;
  u8 *p;
  s16 idx;
  u8 *e;
  base = g_render_data_base;
  i = 0;
  if (i < *((s32 *)(base + 0x8918)))
  {
    p = base;
    do
    {
    idx = *((s16 *) (p + 0x1BD4));
    if (idx > (-1))
    {
      e = D_00586640 + (idx * 0xB8);
      *((s16 *) (e + 0xC)) = 0;
      *((s16 *) (e + 0xE)) = 0;
      *((s16 *) (e + 0x10)) = 0;
      *((s16 *) (e + 0x12)) = 0;
      *((s16 *) (e + 0x6C)) = 0;
      *((s16 *) (e + 0x6E)) = 0;
      *((s16 *) (e + 0x70)) = 0;
      *((s16 *) (e + 0x72)) = 0;
      memset_00125858(e + 0x28, 0, 0x40);
      memset_00125858(e + 0x74, 0, 0x40);
    }
    p += 0x2030;
    ++i;
    } while (i < *((s32 *)(base + 0x8918)));
  }
}
