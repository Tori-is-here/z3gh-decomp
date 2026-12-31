#include "m2c_prelude.h"
typedef struct Context Context;
typedef struct Selection { u8 unknown_00[0x14]; s16 first; s16 second; } Selection;
typedef struct Animation { u8 unknown_000[0x52C]; Context *context; u8 unknown_530[0x24]; s32 context_index; u8 unknown_558[0x128]; } Animation;
typedef struct Actor {
    u8 unknown_0000[0x650];
    Animation first;
    Animation second;
    u8 unknown_1350[0x9A4];
    Selection *selection;
    s32 unknown_1CF8;
    s32 mode;
    u8 unknown_1D00[0xB8];
    Context *contexts[8];
} Actor;
extern void select_character_animation_variant(Animation *, s32);
extern s32 refresh_character_animation_resource_binding(Animation *);
extern void release_character_resource_context(Context *);
static inline void unbind(Animation *animation)
{
    select_character_animation_variant(animation, -1);
    refresh_character_animation_resource_binding(animation);
}
void release_unselected_character_render_contexts(Actor *actor, s32 kept)
{
    s32 i;

    if (actor->mode == 0x2A)
        return;
    for (i = 0; i < 8; i++) {
        if (i != actor->first.context_index && i != actor->selection->first && i != actor->selection->second && i != kept
            && actor->contexts[i] != 0) {
            if (actor->first.context == actor->contexts[i])
                unbind(&actor->first);
            if (actor->second.context == actor->contexts[i])
                unbind(&actor->second);
            release_character_resource_context(actor->contexts[i]);
            actor->contexts[i] = 0;
        }
    }
}
