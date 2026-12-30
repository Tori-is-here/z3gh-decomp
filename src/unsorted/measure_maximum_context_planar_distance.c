#include "m2c_prelude.h"
#include "common.h"
#include "vu_inline.h"

typedef struct Actor {
    u8 unknown_0000[0x650];
    f32 position[4];
    u8 unknown_0660[0x19D0];
} Actor;
typedef struct Scene {
    u8 unknown_0000[0x830];
    Actor actors[16];
    u8 unknown_20B30[4];
} Scene;
typedef struct SceneCounts {
    u8 unknown_0000[0x8918];
    s32 actor_count;
} SceneCounts;
extern Scene *g_render_data_base;
extern f32 sqrtf(f32);

static inline f32 planar_length(f32 *difference)
{
    difference[1] = 0.0f;
    return sqrtf(difference[0] * difference[0] + difference[2] * difference[2]);
}

f32 measure_maximum_context_planar_distance(Actor *actor)
{
    f32 difference[4];
    f32 maximum = 0.0f;
    Scene *scene = g_render_data_base;
    s32 i;

    if (actor != 0) {
        for (i = 0; i < ((SceneCounts *)scene)->actor_count; i++) {
            Actor *other = &scene->actors[i];

            if (actor != other) {
                f32 distance;


                vu_subtract(difference, actor->position, other->position);
                distance = planar_length(difference);
                if (maximum < distance)
                    maximum = distance;
            }
        }
    } else {
        f32 z;

        vu_subtract(difference, g_render_data_base->actors[0].position, g_render_data_base->actors[1].position);
        z = difference[2];
        maximum = sqrtf(difference[0] * difference[0] + z * z);
    }
    return maximum;
}
