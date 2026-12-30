#include "m2c_prelude.h"
u8 *get_current_collision_scene_record(void);
s32 exchange_render_packed_color_word(s32);
void set_render_alpha_factor(f32);
void update_render_state_words(s32,s32,s32,s32,s32);
extern u8 *g_render_data_base;
extern u8 *D_0042823C;
extern union { u128 quad; f32 lanes[4]; } D_004D2790;
void func_001F6BE0(u8 *arg0)
{
  u8 *src;
  u8 *dst;
  {
    u32 flags = *(u32 *)(arg0 + 0x20);
    if ((flags & 0x800) || (flags & 0x8000))
    {
      if (*(s32 *)(arg0 + 0x30))
      {
        src = get_current_collision_scene_record();
        dst = (u8 *)&D_004D2790;
        /* VU0 macro code */
        asm volatile {
          lqc2 vf1, 0(src)
          sqc2 vf1, 0(dst)
        }
        D_004D2790.lanes[3] = 1.0f;
        D_0042823C = (u8 *)&D_004D2790;
      }
      if (!((*((f32 *) (((u8 *) g_render_data_base) + 0x896C))) <= 0.0f))
      {
        exchange_render_packed_color_word(*((s32 *) (((u8 *) g_render_data_base) + 0x8968)));
        set_render_alpha_factor(*((f32 *) (((u8 *) g_render_data_base) + 0x896C)));
        update_render_state_words(0x8000, 0, 0, 0x8000, 0);
      }
    }
  }
}
