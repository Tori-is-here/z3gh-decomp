#include "m2c_prelude.h"

typedef struct Request { u8 unknown_00[8]; s32 route; s32 state; } Request;
extern void configure_character_audio_resource_request(Request *, s32, s32, s32);
extern void set_audio_route_state(s32, char);
void begin_character_audio_resource_transition(Request *request, s32 category, s32 selection, s32 route)
{
    configure_character_audio_resource_request(request, category, selection, route);
    if ((u32)(request->state - 1) < 2) {
        s32 index = request->route;
        if (index >= 0 && index < 5) {
            set_audio_route_state(index, 0);
            request->state = 3;
        }
    }
}
