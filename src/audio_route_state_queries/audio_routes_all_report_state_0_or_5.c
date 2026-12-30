#include "m2c_prelude.h"

s32 ADXT_GetStat();
extern s8 D_00427E84;
typedef struct { s32 h; s32 stat; s32 p[2]; } Route;
extern Route *g_audio_route_table_00427E8C;

s32 audio_routes_all_report_state_0_or_5(s32 arg0)
{
  s32 st;
  s32 i;
  Route *r;
  if (arg0 != -1)
  {
    r = &g_audio_route_table_00427E8C[arg0];
    st = r->stat = ADXT_GetStat(r->h);
    if (st != 0 && st != 5)
      return 0;
    goto done;
  }
  for (i = 0, r = g_audio_route_table_00427E8C; i < D_00427E84; i++, r++)
  {
    st = r->stat = ADXT_GetStat(r->h);
    if (st != 0 && st != 5)
      return 0;
  }
done:
  return 1;
}
