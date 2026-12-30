#include "m2c_prelude.h"
M2C_UNK func_002580A0();
M2C_UNK func_00258180();
u8 *func_0025E760();
M2C_UNK load_default_render_state_record();
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
M2C_UNK retire_tcb_record();
void set_render_record_value(void *, s32, f32);
M2C_UNK set_resource_translation_context();
M2C_UNK update_render_animation_node();
extern u8 *D_00427A04;
extern s32 g_mode_render_context_reset_word_00427EB8, D_004282F8, D_004282FC, D_00428300;
extern f32 D_00428304;
extern s32 D_00428320;
extern s32 D_00541C20[];
extern u8 *D_00541C8C[];
typedef struct State {
 f32 time;
 s32 unk4, active, slot;
 u8 *render;
 s32 unk14, unk18, unk1c, resource, entry, transform;
} State;
typedef struct Lookup { u8 *ptr; s32 unk4; s16 index; } Lookup;
void func_0023B8C0(State *self)
{
  Lookup result;
  f32 *value;
  f32 *other;
  f32 t;
  f32 old;
  f32 limit;
  f32 height;
  s32 *slot;
  u8 *data;
  u8 *base;
  s32 start;
  base = D_00427A04;
  t = self->time + D_00428304;
  self->time = t;
  if (!(t < 85.0f))
  {
    s32 index = self->slot;
    if (D_00428320)
    {
      slot = &D_00541C20[index];
      if (*slot)
      {
        retire_tcb_record(*slot);
        *slot = 0;
      }
    }
    return;
  }
  if ((self->active == 1) && D_00541C8C[0])
  {
    other = (f32 *) (D_00541C8C[0] + 0x30);
    if (!(t < 8.0f))
    {
      if ((*other) < 8.0f)
      {
        self->time = 8.0f;
      }
      else
      {
        self->time = 8.0f;
        *other = 8.0f;
        self->active = 0;
      }
    }
    else
    {
      if (!((*other) < 8.0f))
      {
        *other = 8.0f;
      }
    }
  }
  if (self->render)
  {
    s32 context = *((s32 *) (base + 0x1110));
    D_004282F8 = context;
    D_00428300 = 0x04010000;
    D_004282FC = 0;
    set_resource_translation_context(context, 0x04010000);
    g_mode_render_context_reset_word_00427EB8 = 0;
    push_render_state_record(0);
    load_default_render_state_record(0);
    set_render_record_value(self->render, 1, self->time);
    update_render_animation_node(self->render);
    pop_render_state_record();
    func_002580A0(self->transform, (*((u8 **) (self->render + 0x30))) + 0x40);
    data = *((u8 **) (self->render + 0x30));
    old = *((f32 *) (data + 0x40));
    *((f32 *) (data + 0x40)) = *((f32 *) (data + 0x48));
    *((f32 *) ((*((u8 **) (self->render + 0x30))) + 0x48)) = old;
  }
  func_00258180(*((s32 *) (&((s32 *) (base + 0x114C))[self->resource])), self->entry, &result);
  base = (s32 *) (result.ptr + 0x18);
  slot = base;
  data = (u8 *) (*((s32 *) (result.ptr + 0x14)) + (s32) result.ptr);
  start = *slot;
  height = (f32) (*((s16 *) ((result.ptr + (*((s32 *) (data + ((result.index - start) * 4))))) + 0x10)));
  data = *((u8 **) (func_0025E760(self->render, 0x8D, data, result.ptr) + 0x30));
  value = (f32 *) (data + 0x30);
  limit = -height;
  if ((*value) < limit)
  {
    *value = limit;
  }
  value = (f32 *) func_0025E760(self->render, 0x8E);
  limit = 564.0f - height;
  value = (*((f32 **) (((u8 *) value) + 0x30))) + 8;
  if ((*value) < limit)
  {
    *value = limit;
  }
}
