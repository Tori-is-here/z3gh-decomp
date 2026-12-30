#include "m2c_prelude.h"

void func_001F3610();
void func_001F3620(s32, s16);
void func_002C5420(void *);
void func_002C5530();
void func_002C7D60();
s64 func_00312BC0(void *);
extern u8 *g_mode_reset_word_004284DC;

void func_00312CC0(void *arg0)
{
  u8 buf[0x40];

  switch (*(s32 *)(g_mode_reset_word_004284DC + 0x27C))
  {
    case 0:
    case 1:
    case 2:
      break;
    case 3:
      func_002C5420(buf);
      func_001F3620(0x1B, (s16)func_00312BC0(buf));
      func_002C5530();
      func_002C7D60();
      func_001F3610();
      *(s32 *)((u8 *)arg0 + 0x1C) = 0;
      break;
  }
}
