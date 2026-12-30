#include "m2c_prelude.h"

s32 ADXT_GetStat();
M2C_UNK adxt_stop();
extern s8 D_00427E84;
extern u8 *g_audio_route_table_00427E8C;

void cleanup_audio_routes(s32 arg0)
{
  s32 i;
  volatile s32 *p;
  if (arg0 != -1)
  {
    p = (s32 *) (g_audio_route_table_00427E8C + (arg0 * 0x10));
    p[1] = ADXT_GetStat(p[0]);
    if ((p[1] != 0) && (p[1] != 5))
    {
      adxt_stop(p[0]);
    }
    p[1] = 0;
    return;
  }
  for (i = 0, p = (s32 *) g_audio_route_table_00427E8C; i < D_00427E84; i++, p += 4)
  {
    p[1] = ADXT_GetStat(p[0]);
    if ((p[1] != 0) && (p[1] != 5))
    {
      adxt_stop(p[0]);
    }
    p[1] = 0;
  }
}
