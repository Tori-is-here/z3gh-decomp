#include "m2c_prelude.h"

M2C_UNK advance_effect_render_track();
M2C_UNK advance_effect_timeline_track();
M2C_UNK install_character_transform_resource_context();

typedef struct { s32 pad0[2]; s32 resource; s32 timeline; } EffectTrack;
void cleanup_script_global_action_context(void *arg0)
{
    EffectTrack *track = *((EffectTrack **)(((s8 *)arg0) + 0x10));
    if (track->timeline != 0) {
        advance_effect_timeline_track(track);
    }
    if (track->resource != 0) {
        advance_effect_render_track(track);
        install_character_transform_resource_context(*((s32 *)track->resource));
    }
}
