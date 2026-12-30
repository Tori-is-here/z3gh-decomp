#include "m2c_prelude.h"

M2C_UNK func_00295050();
s32 acquire_render_record_node(s32 a, float b);
M2C_UNK collect_render_node_graph();
extern void *g_mode_reset_word_00428464;

void func_002A1060(void)
{
  s32 temp_a0;
  s32 temp_s0;
  *((s8 *) (((s8 *) g_mode_reset_word_00428464) + 0x1B2)) = 1;
  if ((*((s8 *) (((s8 *) g_mode_reset_word_00428464) + 0x1B1))) == 1)
  {
    *((s8 *) (((s8 *) g_mode_reset_word_00428464) + 0x1B1)) = 2;
  }
  if ((*((s8 *) (((s8 *) g_mode_reset_word_00428464) + 0x1B1))) == 2)
  {
    temp_a0 = *((s32 *) (((s8 *) g_mode_reset_word_00428464) + 0x68));
    temp_s0 = *((s32 *) (((s8 *) g_mode_reset_word_00428464) + 0x24));
    if (temp_a0 != 0)
    {
      collect_render_node_graph(temp_a0, 1);
    }
    *((s32 *) (((s8 *) g_mode_reset_word_00428464) + 0x68)) = acquire_render_record_node(*((s32 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (((s8 *) g_mode_reset_word_00428464) + 0x58)))) + 0x1C)))) + 4)), 0.0f);
    func_00295050(temp_s0, ((u8 *) g_mode_reset_word_00428464) + 0x68, *((s32 *) (((s8 *) g_mode_reset_word_00428464) + 0x60)), 0x500000, 0, 0);
  }
}
