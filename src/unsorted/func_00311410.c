#include "m2c_prelude.h"

M2C_UNK func_002B0D10();
M2C_UNK func_002B0DA0();
M2C_UNK func_002B0E30();
M2C_UNK func_002B16A0();
M2C_UNK func_002B1760();
M2C_UNK func_002B1810();
M2C_UNK func_002B18F0();
M2C_UNK launch_script_thread_from_callback_slot();
M2C_UNK thunk_FUN_002B18E0();
M2C_UNK thunk_FUN_002B1980();
extern void *g_mode_reset_word_0042855C;

void func_00311410(void)
{
  s8 *s0 = (s8 *) g_mode_reset_word_0042855C;
  s8 *p;
  p = *(s8 **)(s0 + 0x70);
  thunk_FUN_002B1980(*(s32 *)(s0 + 4), 0, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0x74);
  func_002B18F0(*(s32 *)(s0 + 4), 0, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0x78);
  thunk_FUN_002B18E0(*(s32 *)(s0 + 4), 0, 0, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0x58);
  thunk_FUN_002B1980(*(s32 *)(s0 + 4), 1, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0x5C);
  func_002B18F0(*(s32 *)(s0 + 4), 1, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0x60);
  thunk_FUN_002B18E0(*(s32 *)(s0 + 4), 1, 0, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0x34);
  func_002B1760(*(s32 *)(s0 + 4), 0, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0x40);
  func_002B16A0(*(s32 *)(s0 + 4), 0, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0x44);
  func_002B16A0(*(s32 *)(s0 + 4), 1, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0xD4);
  func_002B0E30(*(s32 *)(s0 + 4), 0, p, *(s32 *)(p + 0x50), *(s32 *)(p + 0x44));
  p = *(s8 **)(s0 + 0xD0);
  func_002B0DA0(*(s32 *)(s0 + 4), 0xF, p, *(s32 *)(p + 0x50), *(s32 *)(p + 0x44));
  p = *(s8 **)(s0 + 0xCC);
  func_002B0D10(*(s32 *)(s0 + 4), 0xF, p, *(s32 *)(p + 0x50), *(s32 *)(p + 0x44));
  p = *(s8 **)(s0 + 0x8C);
  thunk_FUN_002B1980(*(s32 *)(s0 + 4), 2, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0x90);
  func_002B18F0(*(s32 *)(s0 + 4), 2, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0x94);
  thunk_FUN_002B18E0(*(s32 *)(s0 + 4), 2, 0, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0x98);
  func_002B1810(*(s32 *)(s0 + 4), 2, 0, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0x9C);
  thunk_FUN_002B1980(*(s32 *)(s0 + 4), 3, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0xA0);
  func_002B18F0(*(s32 *)(s0 + 4), 3, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0xA4);
  thunk_FUN_002B18E0(*(s32 *)(s0 + 4), 3, 0, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0xA8);
  func_002B1810(*(s32 *)(s0 + 4), 3, 0, p, *(s32 *)(p + 0x50));
  launch_script_thread_from_callback_slot(*(s32 *)(s0 + 4), 0);
}
