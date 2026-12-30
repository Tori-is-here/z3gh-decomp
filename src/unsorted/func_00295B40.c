#include "m2c_prelude.h"

void func_0012FD00(void);
void configure_view_projection_state(void *p, float a, float b);
void fill_default_view_projection_parameters(void *p);
void pop_vu_register_states(s32);
void process_transform_matrix_descriptor(u8 **);
void push_vu_register_state(s32);
void set_resource_translation_context(u8 *, s32);
void set_vu_matrix_translation_xyz(float, float, float);
void transform_four_vectors_with_two_global_matrices(const void *);
extern f32 g_mode_vu_render_state_context_003A7000[];
extern u8 *g_mode_reset_word_00428454;
extern f32 D_0044AAB8[];
extern f32 D_0044AABC[];
extern f32 D_0044AAC0[];
extern f32 D_0044AAC4[];
extern f32 D_0044AAF8[];
extern f32 D_0044AAFC[];
extern f32 D_0044AB00[];
extern f32 D_0044AB04[];

void func_00295B40(void)
{
  s32 sp70[4] __attribute__((aligned(16)));
  s32 sp10[24];
  *D_0044AAB8 = *((f32 *) (((s8 *) g_mode_reset_word_00428454) + 0x1AB8));
  *D_0044AAF8 = *((f32 *) (((s8 *) g_mode_reset_word_00428454) + 0x1ABC));
  *D_0044AABC = *((f32 *) (((s8 *) g_mode_reset_word_00428454) + 0x1AC0));
  *D_0044AAFC = *((f32 *) (((s8 *) g_mode_reset_word_00428454) + 0x1AC4));
  *D_0044AAC0 = *((f32 *) (((s8 *) g_mode_reset_word_00428454) + 0x1AC8));
  *D_0044AB00 = *((f32 *) (((s8 *) g_mode_reset_word_00428454) + 0x1ACC));
  *D_0044AAC4 = *((f32 *) (((s8 *) g_mode_reset_word_00428454) + 0x1AD0));
  *D_0044AB04 = *((f32 *) (((s8 *) g_mode_reset_word_00428454) + 0x1AD4));
  push_vu_register_state(0);
  fill_default_view_projection_parameters(sp10);
  configure_view_projection_state(sp10, 0.0f, 0.0f);
  transform_four_vectors_with_two_global_matrices(g_mode_vu_render_state_context_003A7000);
  {
    u8 *vu_ptr0 = (u8 *) (sp70);
    /* VU0 macro code */
asm volatile {
sqc2 vf31, 0(vu_ptr0)
}
  }
  { f32 x=0.0f; f32 y=0.0f; f32 z=0.0f; set_vu_matrix_translation_xyz(x,y,z); }
  set_resource_translation_context(*((u8 **) (((s8 *) g_mode_reset_word_00428454) + 0x274)), 0x400000);
  process_transform_matrix_descriptor(*((u8 ***) (((s8 *) g_mode_reset_word_00428454) + 0x230)));
  set_resource_translation_context(*((u8 **) (((s8 *) g_mode_reset_word_00428454) + 0x278)), 0x410000);
  process_transform_matrix_descriptor(*((u8 ***) (((s8 *) g_mode_reset_word_00428454) + 0x234)));
  func_0012FD00();
  pop_vu_register_states(1);
}
