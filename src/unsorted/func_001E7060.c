/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_1D5B30.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: rewritten to match the Greatest Hits release. */
#include "m2c_prelude.h"
typedef struct Actor Actor;
typedef struct Rig { u8 unknown_000[0x568]; Actor *actor; u8 unknown_56C[0xE0]; f32 speed; } Rig;
typedef struct Fade { Rig *rig; f32 time; s32 phase; s32 costume; } Fade;
typedef struct Task { u8 unknown_00[0x30]; u8 work[0x10]; } Task;
typedef struct Overlay { f32 alpha; u32 priority; u32 inner_color; u32 outer_color; } Overlay;
typedef struct Render { u8 unknown_0000[0x892C]; s32 is_paused; f32 speed; } Render;
extern Render *g_render_data_base;
extern void refresh_character_slot_resource_state(Actor *, s32);
extern void select_character_animation_variant_for_meta_index(Actor *, s32);
extern void func_001EA470(s32, s32, s32, s32, f32, f32);
extern void insert_character_state_record_by_unsigned_key(Actor *, Overlay *);
extern void retire_tcb_record(Task *);
static inline f32 clamp(f32 value)
{
    return value > 1.0f ? 1.0f : value < 0.0f ? 0.0f : value;
}
void func_001E7060(Task *task)
{
    Fade *fade = (Fade *)task->work;
    Render *render = g_render_data_base;
    Rig *rig = fade->rig;
    Actor *actor = rig->actor;
    Overlay overlay;
    f32 alpha;

    if (render->is_paused == 0)
        fade->time += render->speed * rig->speed;
    if (fade->phase == 0)
        alpha = fade->time / 5.0f;
    else
        alpha = (15.0f - fade->time) / 15.0f;
    alpha = clamp(alpha);
    if (!(fade->time <= 15.0f)) {
        switch (fade->phase) {
        case 0:
            refresh_character_slot_resource_state(actor, fade->costume);
            select_character_animation_variant_for_meta_index(actor, fade->costume);
            func_001EA470(1, 0x15, 0, 0, 0.0f, 1.0f);
            fade->time = 0.0f;
            fade->phase = 1;
            break;
        case 1:
            retire_tcb_record(task);
            return;
        }
    }
    overlay.alpha = alpha;
    overlay.priority = 0x1000;
    overlay.inner_color = 0xFFFFFF;
    overlay.outer_color = 0xFFFFFF;
    insert_character_state_record_by_unsigned_key(actor, &overlay);
}
