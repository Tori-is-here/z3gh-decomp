#include "m2c_prelude.h"

extern void set_audio_route_state(int route_index, char state);
void advance_character_audio_resource_transition(u8 *record)
{
    if ((u32)(*(s32 *)(record + 0xC) - 1) < 2) {
        s32 route = *(s32 *)(record + 8);
        if (route >= 0 && route < 5) {
            set_audio_route_state(route, 0);
            *(s32 *)(record + 0xC) = 3;
        }
    }
}
