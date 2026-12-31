/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/char_disp.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: rewritten to match the Greatest Hits release. */
#include "m2c_prelude.h"
typedef struct Track { s32 voice; s32 music; u8 unknown_08[0x14]; s32 node; f32 volume; u8 unknown_24[4]; f32 current_volume; } Track;
typedef struct Channel { u8 unknown_00[0x10]; s32 node; u8 unknown_14[0x1C]; } Channel;
typedef struct Sequencer {
    s32 step_count;
    u8 unknown_04[8];
    s32 track_count;
    u8 unknown_10[0x20];
    s32 step;
    u8 unknown_34[0xC];
    s32 buttons;
    u8 unknown_44[0xC];
    Track **steps;
    u8 unknown_54[8];
    Channel *channels;
} Sequencer;
typedef struct Pad { u16 pressed; u8 unknown_02[0xB6]; } Pad;
extern Sequencer *D_0042847C;
extern s8 D_0046A5D6[];
extern Pad D_0058664E[];
extern s32 func_002A5630(void);
extern void set_render_record_value(s32, s32, f32);
extern void set_audio_route_state(s32, s32);
extern void cleanup_audio_routes(s32);
static inline s32 is_released(s32 button)
{
    return !((u16)(D_0042847C->buttons & D_0058664E[D_0046A5D6[0]].pressed) & button);
}
static inline void update_volumes(Sequencer *sequencer)
{
    s32 i;

    for (i = 0; i < sequencer->track_count; i++) {
        Track *track = &sequencer->steps[sequencer->step][i];
        Channel *channel = &sequencer->channels[i];

        if (track->music >= 0 && track->current_volume < track->volume) {
            set_render_record_value(channel->node, 1, track->volume);
            track->current_volume = track->volume;
        }
        if (track->voice >= 0 && track->current_volume < track->volume) {
            set_render_record_value(track->node, 1, track->volume);
            track->current_volume = track->volume;
        }
    }
}
s32 func_002A5480(void)
{
    Sequencer *sequencer = D_0042847C;
    s32 i;

    if (func_002A5630() == 0) {
        sequencer->step++;
    } else if (!is_released(0x4000)) {
        update_volumes(sequencer);
        for (i = 1; i < 4; i++) {
            set_audio_route_state(i, 1);
            cleanup_audio_routes(i);
        }
        sequencer->step++;
    }
    return sequencer->step < sequencer->step_count;
}
