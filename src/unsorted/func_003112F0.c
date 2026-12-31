#include "m2c_prelude.h"

typedef struct AudioSettings {
    u8 pad[0x34];
    f32 route0;
    f32 master;
    f32 routes;
} AudioSettings;
extern u8 D_00496098[];
extern void *g_mode_reset_word_00428560;
extern void func_002B05F0(s32);
extern void cleanup_audio_routes(s32);
extern void set_audio_route_gain(s32, f32);
extern void release_pool_block(u8 *);
void func_003112F0(s32 *slot)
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
    if (g_mode_reset_word_00428560 != 0) {
        release_pool_block((u8 *)(s32)g_mode_reset_word_00428560);
        g_mode_reset_word_00428560 = 0;
    }
    func_002B05F0(*slot);
}
