#include "m2c_prelude.h"

M2C_UNK func_0026F9A0();
M2C_UNK func_0026FAE0();
void *memset_00125858(void *, s32, u32);
s32 query_render_animation_mask(s32, f32);
extern f32 D_0042803C;
extern u8 *D_0042838C;
extern void func_0026F770(u8 *);

void func_00270C10(u8 *arg0)
{
  u8 *temp_s1;
  u8 *temp_s0;
  void (*callback)(u8 *);
  u8 *state;
  s32 mask;
  u8 *temp_v0;
  temp_s1 = arg0 + 0x30;
  func_0026F9A0();
  func_0026FAE0();
  mask = -1;
  mask &= query_render_animation_mask(*((s32 *) ((*((u8 **) ((*((u8 **) (D_0042838C + 0x24))) + 0x1C))) + ((*((s32 *) (D_0042838C + 0xF0))) * 4))), ((f32) (*((s32 *) (D_0042838C + 0xF8)))) * D_0042803C);
  if (mask == 0xFF)
  {
    state = D_0042838C;
    *((s32 *) (state + 0x1E0)) = 0x13;
    *((s32 *) (state + 0x1E8)) = 0;
    temp_s0 = D_0042838C + 0x210;
    *((s32 *) temp_s0) = 0x36;
    *((s32 *) (temp_s0 + 8)) = 0;
    memset_00125858(temp_s0 + 0x10, 0, 0x20);
    ((s32 *) (temp_s0 + 0x10))[*((s32 *) (D_0042838C + 0x54))] = 0x39;
    state = D_0042838C;
    temp_v0 = state + 0xF0;
    *((s32 *) temp_v0) = 0x41;
    *((s32 *) (temp_v0 + 8)) = 0;
    memset_00125858(temp_v0 + 0x10, 0, 0x20);
    *((s32 *) (temp_s1 + 8)) = *((s32 *) (D_0042838C + 0x54));
    *((s32 *) (temp_s1 + 0xC)) = 3;
    if (func_0026F770 == 0) callback = 0; else callback = func_0026F770;
    *((void (**)(u8 *)) (arg0 + 0x1C)) = callback;
  }
}
