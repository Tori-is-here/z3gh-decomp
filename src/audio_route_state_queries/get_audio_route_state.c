/* Audio-route state queries at 0x0012E340 and 0x0012E380. */
#include "audio_routes.h"

extern int32_t ADXT_GetStat(uint32_t audio_object);

/* Refresh and return one route's cached ADXT status. */
int get_audio_route_state(int route_index)
{
    AudioRouteRecord *record = &g_audio_route_table_00427E8C[route_index];

    record->last_reported_state = ADXT_GetStat(record->audio_object);
    return record->last_reported_state;
}

/* Test one route, or every route for selector -1, for ADXT states 0 or 5. */
int audio_routes_all_report_state_0_or_5(int route_index);
