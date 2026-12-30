#include "m2c_prelude.h"

s32 register_tcb();
extern void *g_mode_reset_word_0042846C;
extern void func_002A33F0();
extern char D_004260D8[];

void func_002A3580(void)
{
  *((s32 *) (((s8 *) g_mode_reset_word_0042846C) + 0x10)) = register_tcb(&func_002A33F0, 0, 0x8000, 2, 0x10000, D_004260D8);
}
