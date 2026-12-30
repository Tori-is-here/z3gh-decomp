#include "m2c_prelude.h"

typedef struct Motion { u8 unknown_000[0x680]; } Motion;
typedef struct Actor { u8 unknown_0000[0x650]; Motion motions[2]; } Actor;
typedef struct Scene { u8 unknown_0000[0x8974]; Actor *actors[2]; } Scene;
typedef struct Step { u8 unknown_00[0x2C]; s32 *arguments; } Step;
extern Scene *g_render_data_base;
extern void select_character_animation_variant_for_meta_index(Actor *, s32);
extern void refresh_character_animation_binding_if_ready(Actor *);
extern void select_character_animation_variant(Motion *, s32);
extern s32 refresh_character_animation_resource_binding(Motion *);
s32 func_001CF320(void *task, Step *step)
{
    s32 *arguments = step->arguments;
    s32 variant = arguments[0];
    s32 slot = arguments[1];
    Actor *actor = g_render_data_base->actors[arguments[2]];
    Motion *motion = &actor->motions[slot];
    if (slot == 0) {
        select_character_animation_variant_for_meta_index(actor, variant);
        refresh_character_animation_binding_if_ready(actor);
    } else {
        select_character_animation_variant(motion, variant);
        refresh_character_animation_resource_binding(motion);
    }
    return 1;
}
