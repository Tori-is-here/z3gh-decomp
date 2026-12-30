#include "m2c_prelude.h"

M2C_UNK adxt_set_out_vol();
M2C_UNK adxt_stop();
extern s32 D_00427E80;
extern s8 D_00427E84;
extern u8 *g_audio_route_table_00427E8C;
extern s32 D_00427E94;
extern s32 D_00427E98;
extern s32 D_00427E9C;

void reset_audio_routes(void)
{
  s32 var_s1;
  u8 *var_s0;
  D_00427E80 = 0x3F800000;
  D_00427E9C = (s32) D_00427E84;
  var_s1 = 0;
  var_s0 = g_audio_route_table_00427E8C;
  while (var_s1 < D_00427E84)
  {
    adxt_stop(*((s32 *) (((s8 *) var_s0) + 0)));
    *((s32 *) (((s8 *) var_s0) + 4)) = 0;
    *((s32 *) (((s8 *) var_s0) + 8)) = 0x3F800000;
    *((s32 *) (((s8 *) var_s0) + 0xC)) = 0;
    adxt_set_out_vol(*((s32 *) (((s8 *) var_s0) + 0)), 0);
    *((s8 *) (D_00427E94 + var_s1)) = var_s1;
    *((s8 *) (D_00427E98 + var_s1)) = 1;
    var_s1 += 1;
    var_s0 += 0x10;
  }

}
