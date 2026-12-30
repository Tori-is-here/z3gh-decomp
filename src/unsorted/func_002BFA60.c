#include "m2c_prelude.h"
s32 func_002ED7B0(void);
void func_002ED7D0(void);
void advance_render_animation_node(void *, float);
void collect_render_queue_records(void *);
void flush_render_queue_records(void);
void set_resource_translation_context(s32, s32);
extern s32 g_mode_render_context_reset_word_00427EB8, D_004282F8, D_004282FC, D_00428300;
extern u8 *g_mode_reset_word_004284D8;
extern void func_002C0620(void);
void func_002BFA60(u8 *arg0)
{
  u8 *record;
  u8 *context = *((u8 **) (arg0 + 0x30));
  s32 resource = *((s32 *) (g_mode_reset_word_004284D8 + 0x10));
  D_004282F8 = resource;
  D_00428300 = 0x1000;
  D_004282FC = 0;
  set_resource_translation_context(resource, 0x1000);
  record = g_mode_reset_word_004284D8;
  g_mode_render_context_reset_word_00427EB8 = 0;
  {
    void *nodes[6] = {0};
    void *node;
    s32 index;
    nodes[0] = *((void **) (context + 0));
    nodes[1] = *((void **) (context + 4));
    nodes[2] = *((void **) (context + 8));
    nodes[3] = *((void **) (context + 0xC));
    nodes[4] = *((void **) (context + 0x40));
    nodes[5] = *((void **) (context + 0x44));
    resource = *((s32 *) (record + 0x10));
    D_004282F8 = resource;
    D_00428300 = 0x1000;
    D_004282FC = 0;
    set_resource_translation_context(resource, 0x1000);
    g_mode_render_context_reset_word_00427EB8 = 0;
    for (index = 0; index < 6; ++index)
    {
      node = nodes[index];
      if (node != 0)
      {
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records(node);
      }
    }

  }
  flush_render_queue_records();
  if (func_002ED7B0() > (3 - 1))
  {
    void *callback;
    func_002ED7D0();
    *((float *) (context + 0x7C)) = 35.0f;
    context[0x71] = 3;
    context[0x75] = 8;
    callback = func_002C0620 == 0 ? 0 : (void *) func_002C0620;
    *((void **)(arg0 + 0x1C)) = callback;
  }
}
