#include "m2c_prelude.h"

void dispatch_descriptor_record_phase_callbacks(u8 *);
s32 push_vu_register_state(const void *);
s32 pop_vu_register_states(u32);
s32 exchange_render_packed_color_word(s32);
u8 *get_current_collision_scene_record(void);
void set_render_alpha_factor(f32);
void set_descriptor_context_pointer(void *);
void set_resource_translation_context(u8 *, s32);
void update_render_state_words(s32, s32, s32, s32, s32);
extern s32 g_mode_render_context_reset_word_00427EB8;
extern u8 *g_render_data_base;
extern u8 *D_0042823C;
extern union { u128 quad; f32 lanes[4]; } D_004D2790;

void func_001F48C0(u8 *arg0)
{
  u8 *record = arg0 + 0x30;
  g_mode_render_context_reset_word_00427EB8 = 0;
  set_resource_translation_context(*((u8 **) (arg0 + 0x38)), 0x02003000);
  {
    u32 flags = *((u32 *) (arg0 + 0x20));
    if ((flags & 0x800) || (flags & 0x8000))
    {
      if ((*((s32 *) (arg0 + 0x30))) != 0)
      {
        u8 *src = get_current_collision_scene_record();
        u8 *dst = (u8 *)&D_004D2790;
        /* VU0 macro code */
        asm volatile {
          lqc2 vf1, 0(src)
          sqc2 vf1, 0(dst)
        }
        D_004D2790.lanes[3] = 1.0f;
        D_0042823C = (u8 *)&D_004D2790;
      }
      if (!((*((f32 *) (g_render_data_base + 0x896C))) <= 0.0f))
      {
        exchange_render_packed_color_word(*((s32 *) (g_render_data_base + 0x8968)));
        set_render_alpha_factor(*((f32 *) (g_render_data_base + 0x896C)));
        update_render_state_words(0x8000, 0, 0, 0x8000, 0);
      }
    }
  }
  /* The phase callbacks can update the live descriptor flags. */
  push_vu_register_state(0);
  {
    const void *transform = *(const void **)(record + 4);
    /* VU0 macro code */
    asm volatile {
      lqc2 vf1, 0(transform)
      vmulax.xyzw acc, vf28, vf1x
      vmadday.xyzw acc, vf29, vf1y
      vmaddaz.xyzw acc, vf30, vf1z
      vmaddw.xyzw vf31, vf31, vf0w
    }
  }
  set_descriptor_context_pointer(*(void **)(record + 0xC));
  dispatch_descriptor_record_phase_callbacks(*(u8 **)(record + 0x10));
  pop_vu_register_states(1);
  {
    u32 flags = *((u32 *) (arg0 + 0x20));
    if ((flags & 0x800) || (flags & 0x8000))
    {
      D_0042823C = 0;
      if (!((*((f32 *) (g_render_data_base + 0x896C))) <= 0.0f))
      {
        update_render_state_words(0, 0x8000, 0, 0, 0);
      }
    }
  }
}
