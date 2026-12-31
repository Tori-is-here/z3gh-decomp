#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Effect {
    u8 unknown_00[0x50];
    f32 position[4], rotation[4];
    void *back, *front;
    u8 unknown_78[8];
} Effect;

typedef struct Group {
    Effect effects[2];
    u8 unknown_100[2];
    s16 count;
} Group;

typedef struct Bank {
    u8 unknown_000[0x1A0];
    void *resource;
} Bank;

typedef struct Actor {
    u8 unknown_0000[0xB9C];
    s32 motion;
    u8 unknown_0BA0[0x11D];
    s8 is_hidden;
    u8 unknown_0CBE[0x1372];
} Actor;

typedef struct RenderData {
    u8 unknown_0000[0x830];
    Actor actors[4];
    u8 unknown_88F0[0xC5];
    s8 is_disabled;
} RenderData;

extern RenderData *g_render_data_base;
extern Group *D_00427A54;
extern Bank *D_00427A58;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void save_vu_matrix_and_load_optional(void *);
extern void apply_quaternion_transform_to_vu_matrix(void *, void *);
extern void set_resource_translation_context(void *, s32);
extern void dispatch_descriptor_record_phase_callbacks(void *);

static inline s32 is_disabled(void)
{
    return g_render_data_base->is_disabled == 1 ? 1 : 0;
}

static inline void draw_effect(Effect *effect, Bank *bank)
{
    g_mode_render_context_reset_word_00427EB8 = 0;
    set_resource_translation_context(bank->resource, 0x03003000);
    if (effect->back != NULL)
        dispatch_descriptor_record_phase_callbacks(effect->back);
    if (effect->front != NULL)
        dispatch_descriptor_record_phase_callbacks(effect->front);
    vu_restore_transform();
}

void func_00246D60(void)
{
    Effect *effect;
    s32 i;
    Actor *actor;
    Bank *bank;

    if (is_disabled())
        return;
    for (i = 0; i < D_00427A54->count; i++) {
        effect = &D_00427A54->effects[i];
        actor = &g_render_data_base->actors[i];
        bank = &D_00427A58[i];

        if (actor->is_hidden == 0 && actor->motion == 14) {
            save_vu_matrix_and_load_optional(NULL);
            apply_quaternion_transform_to_vu_matrix(effect->position, effect->rotation);
            draw_effect(effect, bank);
        }
    }
}
