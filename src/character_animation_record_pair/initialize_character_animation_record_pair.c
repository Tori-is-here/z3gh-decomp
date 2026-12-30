#include "m2c_prelude.h"

M2C_UNK memcpy_001256A0();

void initialize_character_animation_record_pair(u8 *arg0)
{
  s32 buf1[4];
  s32 buf2[4];
  *((s32 *) (((s8 *) arg0) + 0x1870)) = 0;
  buf1[0] = 0;
  buf1[1] = 0xFFFF;
  buf1[2] = 0;
  buf1[3] = 0;
  memcpy_001256A0(arg0 + 0x1874, buf1, 0x10);
  buf2[0] = 0;
  buf2[1] = 0xFFFF;
  buf2[2] = 0;
  buf2[3] = 0;
  memcpy_001256A0(arg0 + 0x1884, buf2, 0x10);
}
