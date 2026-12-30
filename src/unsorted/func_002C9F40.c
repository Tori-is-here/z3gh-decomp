#include "dialog_tcb.h"
#include "tcb_scheduler.h"

M2C_UNK func_00134600();
s64 func_00282AF0();
M2C_UNK func_002831D0();
M2C_UNK func_002C89D0();
M2C_UNK advance_render_animation_node(s32 node, float step);
M2C_UNK collect_render_queue_records();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern void func_002CA860(tcb_record *);

void func_002C9F40(void *arg0)
{
  void (*var_v1)(tcb_record *);
  s32 temp_a0;
  int new_var4;
  s32 temp_a0_2;
  s8 *new_var;
  int new_var5;
  s32 temp_s2;
  s8 *new_var2;
  s32 new_var3;
  void *temp_s0;
  temp_s0 = *((void **) (((s8 *) arg0) + 0x30));
  temp_a0 = *((s32 *) (((s8 *) temp_s0) + 4));
  D_004282F8 = temp_a0;
  D_00428300 = 0x2000;
  D_004282FC = 0;
  D_004282FC = 0;
  set_resource_translation_context(temp_a0, 0x2000);
  new_var = (s8 *) temp_s0;
  g_mode_render_context_reset_word_00427EB8 = 0;
  temp_a0_2 = *((s32 *) (new_var + 4));
  D_004282F8 = temp_a0_2;
  D_00428300 = 0x2000;
  D_004282FC = 0;
  set_resource_translation_context(temp_a0_2, 0x2000);
  g_mode_render_context_reset_word_00427EB8 = 0;
  temp_a0 = (*((s32 *) (((s8 *) temp_s0) + 8))) != 0;
  new_var3 = *((s32 *) (((s8 *) temp_s0) + 8));
  temp_s2 = new_var3;
  if (temp_s2)
  {
    advance_render_animation_node(temp_s2, 1.0f);
    collect_render_queue_records(new_var3);
  }
  func_002C89D0(temp_s0);
  flush_render_queue_records();
  func_00134600(0, 0);
  ;
  if ((((s64) (func_00282AF0(*((u8 **) (new_var + 0xA0))) << 0x38)) >> 0x38) >= 8)
  {
    func_002831D0(*((u8 **) (new_var + 0xA0)));
    *((u8 **) ((new_var2 = (s8 *) temp_s0) + 0xA0)) = 0;
    temp_a0 = *((u8 *) (new_var + 0xC7));
    new_var4 = temp_a0 * 2;
    *((u8 **) (new_var2 + 0xA0)) = func_00283360(3, 134, (temp_a0 + 1) & 0xFF, (s8) temp_a0, *(((u8 *) (new_var4 + ((s32) new_var))) + 0xC8), 0, 0, 3);
    *((s32 *) (new_var + 0xD8)) = 0x42700000;
    var_v1 = &func_002CA860;
    if (var_v1 == 0) var_v1 = 0;
    else var_v1 = &func_002CA860;
    *((s32 *) (((s8 *) arg0) + 0x1C)) = (s32)var_v1;
  }
}
