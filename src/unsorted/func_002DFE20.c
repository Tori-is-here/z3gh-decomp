#include "m2c_prelude.h"

M2C_UNK set_render_record_value(int, int, float);
extern void *g_mode_reset_word_00428500;
extern void func_002E0190();
extern void func_002E5D10();
extern void func_002E8CE0();

void func_002DFE20(void)
{
  void *temp_s0;
  temp_s0 = g_mode_reset_word_00428500;
  *((s32 *) (((s8 *) temp_s0) + 0x3D0)) = 0;
  *((void **) (((s8 *) temp_s0) + 0x370)) = (void *) (&func_002E5D10);
  *((s32 *) (((s8 *) temp_s0) + 0x394)) = 0;
  *((s32 *) (((s8 *) temp_s0) + 0x38C)) = 0;
  set_render_record_value(*((s32 *) (((s8 *) temp_s0) + 0x274)), 1, 0.0f);
  set_render_record_value(*((s32 *) (((s8 *) temp_s0) + 0xC4)), 1, 0.0f);
  set_render_record_value(*((s32 *) (((s8 *) temp_s0) + 0xC8)), 1, 0.0f);
  set_render_record_value(*((s32 *) (((s8 *) temp_s0) + 0xCC)), 1, 0.0f);
  set_render_record_value(*((s32 *) (((s8 *) temp_s0) + 0xD0)), 1, 0.0f);
  set_render_record_value(*((s32 *) (((s8 *) temp_s0) + 0x278)), 1, 0.0f);
  set_render_record_value(*((s32 *) (((s8 *) temp_s0) + 0x27C)), 1, 0.0f);
  set_render_record_value(*((s32 *) (((s8 *) temp_s0) + 0x280)), 1, 0.0f);
  *((void **) (((s8 *) temp_s0) + 0x374)) = (void *) (&func_002E0190);
  set_render_record_value(*((s32 *) (((s8 *) temp_s0) + 0x5C)), 1, 0.0f);
  set_render_record_value(*((s32 *) (((s8 *) temp_s0) + 0x60)), 1, 0.0f);
  *((s32 *) (((s8 *) temp_s0) + 0x3D0)) = 0x41C80000;
  {
    void *ptr = (void *) (*((u32 *) (((s8 *) temp_s0) + 0x348)));
    void *val;
    val = (void *) &func_002E8CE0;
    if (&func_002E8CE0 == 0) val = (void *) 0;
    else val = (void *) &func_002E8CE0;
    *((void **) (((s8 *) ptr) + 0x1C)) = val;
  }
}
