#include "m2c_prelude.h"

void func_002B05F0(s32);
void cleanup_audio_routes(s32);
void set_audio_route_gain(s32, f32);
typedef struct AudioSettings {
    u8 pad[0x34];
    f32 route0;
    f32 master;
    f32 routes;
} AudioSettings;
extern u8 D_00496098[];
void func_003111E0(s32 *arg0)
{
    AudioSettings *settings;
    settings = (AudioSettings *)D_00496098;
    set_audio_route_gain(0, settings->route0);
    set_audio_route_gain(1, settings->routes);
    set_audio_route_gain(2, settings->routes);
    set_audio_route_gain(3, settings->routes);
    cleanup_audio_routes(0);
    cleanup_audio_routes(1);
    cleanup_audio_routes(2);
    cleanup_audio_routes(3);
    func_002B05F0(*arg0);
}
