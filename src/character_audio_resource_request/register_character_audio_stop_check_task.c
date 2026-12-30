#include "m2c_prelude.h"

s32 register_tcb(void *fn, s32 a, s32 b, s32 c, s32 d, void *e);
extern s32 g_character_audio_stop_check_task_00428260;
extern void func_0021A990();
extern char D_004219F8[];

void register_character_audio_stop_check_task(void)
{
  g_character_audio_stop_check_task_00428260 = register_tcb(&func_0021A990, 0, 0x9F00, 0x20, 0x800001, D_004219F8);
}
