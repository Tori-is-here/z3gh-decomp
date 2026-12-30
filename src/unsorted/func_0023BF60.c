#include "m2c_prelude.h"

s32 func_0021E790(s32);
s32 func_0021E7B0(s32);
void collect_and_render_records_for_node(s32);
void set_resource_translation_context();
typedef struct { s16 a; s16 pad[5]; } E12;
extern E12 D_00421FB2[];
extern void (*D_004221A0[])(s32);
extern u8 *D_00427A04;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern u8 *g_render_data_base;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 D_00541C20[];

void func_0023BF60(u8 *arg0)
{
  s32 *s1 = (s32 *)(arg0 + 0x30);
  u8 *s0;
  s32 idx;
  s32 a0, a1;
  s0 = D_00427A04;
  if (*(s8 *)(g_render_data_base + 0x89B5) == 1) return;
  if (*s1 < 0x14) {
    if (func_0021E790(0x10) == 0) return;
  } else {
    if (func_0021E7B0(0x10) == 0) return;
  }
  idx = *s1;
  if (D_004221A0[idx] != 0) {
    D_004221A0[idx](D_00541C20[idx] + 0x30);
    return;
  }
  if (s1[1] == 0) return;
  a0 = 0;
  a1 = 0;
  switch (D_00421FB2[idx].a) {
  case 0:
    a0 = *(s32 *)(s0 + 0x115C);
    a1 = 0x04030000;
    break;
  case 1:
    a0 = *(s32 *)(s0 + 0x1110);
    a1 = 0x04010000;
    break;
  }
  D_004282F8 = a0;
  D_00428300 = a1;
  D_004282FC = 0;
  set_resource_translation_context(a0, a1);
  g_mode_render_context_reset_word_00427EB8 = 0;
  collect_and_render_records_for_node(s1[1]);
}
