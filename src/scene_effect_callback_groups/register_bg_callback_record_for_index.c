#include "m2c_prelude.h"

u8 *register_priority_ordered_record();
extern M2C_UNK D_00420EF0[];
extern s32 D_004D27D4[];
extern s32 D_004D27E0[];
extern void func_001F5DE0();
extern void func_001F5F70();

typedef struct { u8 pad[0x10]; s32 count; u8 pad2[8]; s8 *arr; } Inner;

void register_bg_callback_record_for_index(s32 arg0)
{
  u8 *temp_s0;
  u8 *temp_v0;
  Inner *v1;
  s32 flags;
  s32 i;
  s8 *p;
  temp_s0 = (u8 *)(*(s32 *)((s8 *)(*D_004D27D4 + *D_004D27E0 * 0x24) + 0xC) + arg0 * 32);
  temp_v0 = register_priority_ordered_record(0x81000000, D_00420EF0, temp_s0, func_001F5DE0, func_001F5F70);
  *(s32 *)(temp_v0 + 0x20) &= ~0x40;
  *(s32 *)(temp_v0 + 0x20) |= 0x40;
  v1 = **(Inner ***)(**(u8 ***)(temp_s0 + 4) + 0x1C);
  flags = 0;
  if (v1 != 0)
  {
    i = 0;
    if (i < v1->count)
    {
      p = v1->arr;
      do
      {
        if (*p == 0x58)
          flags |= 0x200;
        i++;
        p += 0x20;
      } while (i < v1->count);
    }
  }
  *(s32 *)(temp_v0 + 0x20) &= ~flags;
  *(s32 *)(temp_v0 + 0x20) |= flags;
}
