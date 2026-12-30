#include "m2c_prelude.h"

s32 build_render_node_from_source(s32 a, float b);
s32 register_tcb(void *a, void *b, s32 c, s32 d, s32 e, void *f);
void set_resource_translation_context(s32 a, s32 b);
extern u8 *D_00427A04;
extern u8 D_00426EB0[];
extern u8 D_00426EC0[];
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 D_0057E800[];
extern s32 D_0057E804[];
extern s32 D_0057E858[];
extern s32 D_0057E860[];
extern f32 D_0057E864[];
extern f32 D_0057E868[];
extern void func_002F37D0();
extern void func_002F38E0();
extern void func_002F3920();

void func_002F3B00(void)
{
  u8 *p = D_00427A04;
  s32 *q;
  s32 a;
  D_0057E800[0] = register_tcb(func_002F3920, func_002F38E0, 0x5410, 0x1000, 0x2000000, D_00426EB0);
  q = (s32 *)(D_0057E800[0] + 0x30);
  *q = register_tcb(func_002F37D0, 0, 0x3A40, 0x1000, 0x2000008, D_00426EC0);
  a = *(s32 *)(p + 0x10F0);
  D_004282F8 = a;
  D_00428300 = 0x04001000;
  D_004282FC = 0;
  set_resource_translation_context(a, 0x04001000);
  g_mode_render_context_reset_word_00427EB8 = 0;
  D_0057E858[0] = build_render_node_from_source(**(s32 **)(*(u8 **)(p + 0x10F8) + 0x14), 0.0f);
  D_0057E804[0] = 1;
  D_0057E864[0] = 300.0f;
  D_0057E868[0] = 416.0f;
  D_0057E860[0] = 0xA;
}
