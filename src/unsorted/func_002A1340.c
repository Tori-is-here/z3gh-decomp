#include "m2c_prelude.h"

M2C_UNK dispatch_registered_resource_format();
M2C_UNK release_file_request();
extern void *g_mode_reset_word_00428464;

s32 func_002A1340(void)
{
  s32 var_s1;
  s32 var_s0;
  void *temp_v0;
  void *temp_v0_2;
  void *temp_v1;
  temp_v0 = *((void **) (((s8 *) g_mode_reset_word_00428464) + 0xC));
  if (temp_v0 != ((void *) 0))
  {
    if (*((s16 *) (((s8 *) temp_v0) + 4)) != 3)
    {
      return 1;
    }
    var_s1 = 0;
    var_s0 = 0;
    do
    {
      temp_v1 = ((s8 *) g_mode_reset_word_00428464) + var_s0;
      temp_v0_2 = *((void **) (((s8 *) temp_v1) + 0));
      if (temp_v0_2 != ((void *) 0))
      {
        *((s32 *) (((s8 *) (((s8 *) g_mode_reset_word_00428464) + var_s0)) + 0x10)) = (s32) (*((s32 *) (((s8 *) temp_v0_2) + 0x40)));
        *((s32 *) (((s8 *) (*((void **) (((s8 *) g_mode_reset_word_00428464) + var_s0)))) + 0x40)) = 0;
        release_file_request(*((void **) (((s8 *) g_mode_reset_word_00428464) + var_s0)), 0);
        *((void **) (((s8 *) g_mode_reset_word_00428464) + var_s0)) = 0;
        dispatch_registered_resource_format(*((s32 *) (((s8 *) (*((void **) (((s8 *) (((s8 *) g_mode_reset_word_00428464) + var_s0)) + 0x10)))) + 0x50)));
      }
      var_s1 += 1;
      var_s0 += 4;
    }
    while (var_s1 <= (4 - 1));
    *((s32 *) (((s8 *) g_mode_reset_word_00428464) + 0x58)) = (s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) g_mode_reset_word_00428464) + 0x10)))) + 0x50)));
    *((s32 *) (((s8 *) g_mode_reset_word_00428464) + 0x60)) = (s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) g_mode_reset_word_00428464) + 0x14)))) + 0x50)));
    *((s32 *) (((s8 *) g_mode_reset_word_00428464) + 0x5C)) = (s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) g_mode_reset_word_00428464) + 0x18)))) + 0x50)));
    *((s32 *) (((s8 *) g_mode_reset_word_00428464) + 0x64)) = (s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) g_mode_reset_word_00428464) + 0x1C)))) + 0x50)));
    goto block_8;
  }
  block_8:
  return 0;

}
