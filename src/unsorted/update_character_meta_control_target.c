#include "m2c_prelude.h"

typedef struct Actor { u8 unknown_0000[0xBA4]; s32 form; s32 next_form; u8 unknown_0BAC[0xE9C]; s32 unknown_1A48; u8 unknown_1A4C[0x5AC]; s8 slot; u8 unknown_1FF9[0x16]; s8 unknown_200F; } Actor;
typedef struct Scene { u8 unknown_0000[0x8984]; s16 unknown_8984; } Scene;
extern Scene *g_render_data_base;
extern s32 func_001E2690(Actor *);
extern void register_character_meta_control_transition(void *, s32);
void update_character_meta_control_target(Actor *actor)
{
    s32 form;
    if (g_render_data_base->unknown_8984 != 0 && actor->slot != -1)
        return;
    form = func_001E2690(actor);
    if (actor->form != form && actor->next_form != form) {
    if (actor->unknown_200F == 2) {
        actor->unknown_200F = 0;
        actor->unknown_1A48 = -1;
    }
    register_character_meta_control_transition((u8 *)actor + 0x650, form);
    }
}
