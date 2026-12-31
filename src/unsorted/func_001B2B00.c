#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Character {
    u8 unknown_0000[0xCBE];
    s8 unknown_0CBE;
    u8 unknown_0CBF[0xB84];
    s8 unknown_1843;
    u8 unknown_1844[0x7B4];
    s8 unknown_1FF8;
    u8 unknown_1FF9[0x37];
} Character;

typedef struct RenderData {
    u8 unknown_0000[0x830];
    Character characters[4];
    u8 unknown_88F0[0x28];
    s32 character_count;
    u8 unknown_891C[0x38];
    s32 unknown_8954;
    u8 unknown_8958[0x1C];
    Character *actors[2];
    u8 unknown_897C[0xA];
    s16 mode;
    u8 unknown_8988[4];
    s16 unknown_898C[4];
    u8 unknown_8994[0xC];
    f32 center[4];
    u8 unknown_89B0[0x13D];
    s8 unknown_8AED;
    s8 unknown_8AEE;
    s8 unknown_8AEF;
} RenderData;

extern RenderData *g_render_data_base;
extern void reset_character_meta_control_state(s32);
extern void reset_character_audio_resource_requests(s32);
extern void reset_character_audio_route_gains(s32);
extern f32 query_collision_height(void *, f32, f32);
extern void func_001DE180(Character *, s32);
extern void reset_character_shot_control_runtime(void);
extern void refresh_character_animation_binding_if_ready(Character *);
extern void release_character_render_context_and_components(Character *, s32);
extern void update_character_resource_component_bindings(Character *, s32, Character *);

/* Puts everything of a fight back to its start when the mode is the wanted one. */
s32 func_001B2B00(s32 *event)
{
    RenderData *render = g_render_data_base;
    Character *actor;
    s32 i;

    if (render == 0)
        return 0;
    if (*event != render->mode)
        return 0;
    render->unknown_8954 = 0;
    reset_character_meta_control_state(0);
    render->unknown_8AED = 1;
    render->unknown_8AEE = 0;
    render->unknown_8AEF = 0;
    render->unknown_898C[0] = 0;
    render->unknown_898C[1] = 0;
    render->unknown_898C[2] = 0;
    render->unknown_898C[3] = 0;
    reset_character_audio_resource_requests(0);
    reset_character_audio_route_gains(0);
    vu_clear(render->center);
    render->center[1] = query_collision_height(0, render->center[0], render->center[2]);
    actor = render->actors[0];
    if (actor->unknown_1FF8 == -1) {
        render->unknown_898C[2] = 1;
        actor->unknown_1FF8 = 2;
        func_001DE180(actor, 0);
    } else {
        reset_character_shot_control_runtime();
    }
    for (i = 0; i < render->character_count; i++) {
        actor = &render->characters[i];
        if (actor->unknown_1FF8 != -1)
            actor->unknown_1FF8 = 0;
        actor->unknown_0CBE = 0;
        actor->unknown_1843 = -1;
        refresh_character_animation_binding_if_ready(actor);
        release_character_render_context_and_components(actor, -1);
    }
    update_character_resource_component_bindings(render->actors[0], -1, render->actors[1]);
    update_character_resource_component_bindings(render->actors[1], -1, render->actors[0]);
    return 0;
}
