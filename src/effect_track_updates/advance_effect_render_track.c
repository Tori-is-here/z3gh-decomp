#include "effect_track_updates.h"
#include <stdint.h>
#include "render_object_parameter.h"

extern float D_004D27E4[];
typedef struct { uint8_t pad[0x46c]; uint32_t tables[1]; } RenderResource;
typedef struct { uint8_t pad[0x14]; uint32_t frames; } FrameTable;
typedef struct { uint32_t a, b; int32_t end; uint32_t d; } Frame;
#define WORD_AT(p, o) (*(uint32_t *)((uint8_t *)(p) + (o)))

void advance_effect_render_track(void *action_context)
{
    int table_index;
    float delta_time = D_004D27E4[0];
    EffectTrackState *track = (EffectTrackState *)(*((uint32_t *)(((uint8_t *)action_context) + 8)));
    uint32_t packed;
    if (delta_time < 0.0f) {
        return;
    }
    if (track->enabled != 0) {
        *((float *)(track->resource_address + 0x424)) = track->elapsed_time;
        apply_render_parameter_pair_if_second_nonzero(track->resource_address, 0.0f, track->parameter_1c);
        track->elapsed_time += track->time_scale * delta_time;
        packed =
            *((uint32_t *)(((uint8_t *)track) + 8)) + 1 << 16 | *((uint32_t *)(((uint8_t *)track) + 0x10));
        table_index = ((((int32_t)packed) >> 16) - 1) * 4;
        if (!(track->elapsed_time <
              *((int32_t *)((0xffff & packed) * 16 +
                            ((uint32_t)((FrameTable *)(*(
                                            (uint32_t *)(table_index + track->resource_address + 0x46c))))
                                 ->frames) +
                            8)))) {
            track->elapsed_time = 0.0f;
        }
    }
}
