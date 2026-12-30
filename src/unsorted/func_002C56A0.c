#include "m2c_prelude.h"

s32 register_tcb();
extern void *g_mode_reset_word_004284DC;
extern void func_002C53C0();
extern char D_00426570[];

void func_002C56A0(s32 arg0, s32 arg1)
{
  s32 new_var;
  *((s32 *) (((s8 *) g_mode_reset_word_004284DC) + 0x274)) = arg0;
  new_var = arg1;
  *((s32 *) (((s8 *) g_mode_reset_word_004284DC) + 0x278)) = new_var;
  *((s32 *) (((s8 *) g_mode_reset_word_004284DC) + 0x38)) = register_tcb(&func_002C53C0, 0, arg0, 2, arg1, D_00426570);
}
