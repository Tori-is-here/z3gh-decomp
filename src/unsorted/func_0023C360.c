#include "m2c_prelude.h"
s32 acquire_render_record_node(s32, float); 
s32 build_render_node_from_source(s32, float); 
void set_resource_translation_context(s32, s32); 
extern u8 D_00421FB0[], D_00421FB2[], D_00421FB4[], D_00421FB8[];
extern u8 *D_00427A04;
extern s32 g_mode_render_context_reset_word_00427EB8, D_004282F8, D_004282FC, D_00428300;

s32 func_0023C360(s32 arg0)
{
  s32 result;
  s16 kind;
  s32 new_var[2];
  s32 flags;
  s32 new_var2;
  u8 *src;
  u8 *base;
  ;
  base = D_00427A04;
  ;
  new_var[0] = 0;
  src = 0;
  new_var2 = new_var[0];
  flags = 0;
  switch (*((s16 *) (D_00421FB0 + (arg0 * 12))))
  {
    case 0:
      src = *((u8 **) (base + 0x1160));
      break;

    case 1:
      src = *((u8 **) (base + 0x1114));
      break;

  }

  kind = *((s16 *) (D_00421FB2 + (arg0 * 12)));
  switch (kind)
  {
    case 0:
      flags = *((s32 *) (base + 0x115C));
      new_var[0] = flags;
      flags = 0x04030000;
      break;

    case 1:
      new_var[0] = *((s32 *) (base + 0x1110));
      flags = 0x04010000;
      break;

  }

  if (new_var[0] == 0)
  {
    return 0;
  }
  if (src != 0)
  {
    D_004282F8 = new_var[0];
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(new_var[0], flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
    if ((*((s32 *) (D_00421FB4 + (arg0 * 12)))) == 0)
    {
      return acquire_render_record_node((*((s32 **) (src + 0x1C)))[*((s16 *) (D_00421FB8 + (arg0 * 12)))], 0.0f);
    }
    else
    {
      return build_render_node_from_source((*((s32 **) (src + 0x14)))[*((s16 *) (D_00421FB8 + (arg0 * 12)))], 0.0f);
    }
  }
  else
  {
    return 0;
  }
  return result;
}
