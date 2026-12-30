#include "m2c_prelude.h"
typedef struct Route { void *player; s32 unknown_04; f32 gain; s32 volume; } Route;
extern f32 D_00427E80;
extern s8 D_00427E84;
extern Route *g_audio_route_table_00427E8C;
extern f32 MEM_CopySq4_0011F5F8(f32);
extern void adxt_set_out_vol(void *, s32);
void func_0012E450(f32 gain)
{
    s32 volume;
    s32 i;
    Route *route;
    if (D_00427E80 == gain)
        return;
    for (i = 0, route = g_audio_route_table_00427E8C; i < D_00427E84; i++, route++) {
        f32 level = route->gain * gain;
        if (level <= 0.0001f)
            volume = -999;
        else
            volume = (s32)(200.0f * MEM_CopySq4_0011F5F8(level));
        if (volume != route->volume) {
            adxt_set_out_vol(route->player, volume);
            route->volume = volume;
        }
    }
    D_00427E80 = gain;
}
