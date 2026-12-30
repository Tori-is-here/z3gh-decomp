#include "m2c_prelude.h"

s32 func_002C8670(s32, s32, s32);
void *allocate_pool_block(s32, s32, void *, s32);
void memset_00125858(void *, s32, s32);
void *register_tcb(void *, s32, s32, s32, s32, void *);
void set_global_flag_001F35C0(void);
extern char D_004264D0[];
extern char D_004264E0[];
extern void *g_mode_reset_word_004284D8;
extern void func_002C0F50();

void func_002C1390(s8 arg0, s8 arg1)
{
  u8 *g = g_mode_reset_word_004284D8;
  u8 *p;
  g = *(void **)(g + 0x18) = register_tcb(func_002C0F50, 0, 0x1001, 8, 2, D_004264D0);
  p = *(void **)(g + 0x30) = allocate_pool_block(0x80, 0, D_004264E0, 0x10B);
  memset_00125858(p, 0, 0x80);
  *(s32 *)(p + 0x54) = func_002C8670(0x107D0, 0x2000, 0);
  p[0x78] = arg0;
  p[0x72] = arg1;
  p[0x73] = 2;
  set_global_flag_001F35C0();
}
