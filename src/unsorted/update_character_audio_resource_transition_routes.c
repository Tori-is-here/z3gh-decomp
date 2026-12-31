#include "m2c_prelude.h"

typedef struct Route {
    s32 unknown_00;
    s32 unknown_04;
    s32 id;
    s32 state;
    s32 flags;
    s32 unknown_14[3];
} Route;

extern u8 *g_render_data_base;
extern void set_audio_route_state(s32, s8);

void update_character_audio_resource_transition_routes(s32 is_paused)
{
    s32 i;
    Route *route = (Route *)(g_render_data_base + 0x5C4);
    s32 from = is_paused ? 3 : 1;
    s32 to = is_paused ? 1 : 3;

    for (i = 0; i < 5; i++, route++) {
        if (from == route->state && !(route->flags & 4) && route->id >= 0 && route->id < 5) {
            set_audio_route_state(route->id, is_paused ? 1 : 0);
            route->state = to;
        }
    }
}
