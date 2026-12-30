#include "m2c_prelude.h"

void set_audio_route_gain(s32, float);
extern s32 D_00428160;
extern float D_004960CC[];
extern float D_004960D0[];
extern float D_004960D4[];

void reset_character_audio_route_gains(s32 arg0)
{
    float temp_f22 = D_004960CC[0];
    s32 base = D_00428160 + 0x5C4;
    float temp_f21 = D_004960D0[0];
    float temp_f20 = D_004960D4[0];
    s32 var_a2 = (arg0) ? (0) : (2);
    for (; var_a2 < 5; var_a2++) {
        *((s32 *)(base + (var_a2 << 5))) = 0x3F800000;
    }

    if (arg0 != 0) {
        set_audio_route_gain(0, temp_f22);
        set_audio_route_gain(1, temp_f22);
    }
    set_audio_route_gain(3, temp_f20);
    set_audio_route_gain(4, temp_f20);
    set_audio_route_gain(2, temp_f21);
}
