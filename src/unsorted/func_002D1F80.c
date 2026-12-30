#include "m2c_prelude.h"
extern s32 reconcile_atr_effect_context_mask(void *);
extern void func_002176E0(void *);
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
typedef struct Owner { u8 unknown_0000[0x1350]; s32 side; } Owner;
typedef struct Effect { u8 unknown_00[0x84]; s16 kind; } Effect;
typedef struct Context { Effect *effect; u8 unknown_04[0x10]; Owner *owner; u8 unknown_18[8]; f32 time; s32 unknown_24; f32 limit; u8 unknown_2C[0xC]; s16 flags, state; } Context;
typedef struct Instance { u8 unknown_00[0x20]; Context context; } Instance;
typedef struct Shared { u8 unknown_0000[0x4D86]; s16 flags; } Shared;
extern void func_002CEB50(Context *);
extern s32 (*D_0040F600[])(Context *);
extern Shared *g_shared_state_mask_context;
extern u8 *D_00427A54, *D_00427D24, *g_render_data_base;
static inline s32 get_side(Instance *instance)
{
    Context *context = &instance->context;
    return (instance->context.flags & 0x80) ? 0 : context->owner->side;
}
static inline s32 is_halted(u8 *render)
{
    s32 halted;
    if (render)
        halted = *(s32 *)(render + 0x892C);
    else
        halted = 0;
    return halted;
}
static inline s32 is_timed(u8 *render)
{
    return *(s8 *)(render + 0x8AF2) != 0 && *(f32 *)(render + 0x895C) > 0.0f;
}
static inline s32 is_frozen(u8 *render)
{
    s32 frozen;
    if (render)
        frozen = is_timed(render);
    else
        frozen = 0;
    return frozen;
}
static inline s32 frozen_side(u8 *render)
{
    s32 side;
    if (render)
        side = is_timed(render) ? *(s8 *)(render + 0x8AF3) : -1;
    else
        side = -1;
    return side;
}
void func_002D1F80(Instance *instance)
{
    Context *context = &instance->context;
    s32 side = get_side(instance);
    s32 (*update)(Context *) = D_0040F600[context->effect->kind];
    s32 other;
    if (reconcile_atr_effect_context_mask(instance))
        return;
    {
        Context *current = &instance->context;
        other = get_side(instance);
        if (other == 0 && (g_shared_state_mask_context->flags & 0x800)) {
            if (current->time > 10.0f) {
                current->limit = 10.0f;
                current->time = 10.0f;
            }
        } else if (other == 1 && (g_shared_state_mask_context->flags & 0x400)) {
            if (current->time > 10.0f) {
                current->limit = 10.0f;
                current->time = 10.0f;
            }
        }
    }
    if (*(s16 *)(D_00427A54 + 0x100) == 0) {
        u8 *render = g_render_data_base;
        if (!is_halted(render)) {
            s32 same;
            if (is_frozen(render) && side == frozen_side(render))
                same = 1;
            else
                same = 0;
            if (!same && update(context)) {
                func_002176E0(instance);
                return;
            }
        }
    } else if (context->flags & 0x80) {
        if (update(context)) {
            func_002176E0(instance);
            return;
        }
        push_vu_register_state(*(void **)(D_00427D24 + 0x1A4));
        func_002CEB50(context);
        pop_vu_register_states(1);
        g_shared_state_mask_context->flags &= ~0x800;
        g_shared_state_mask_context->flags &= ~0x400;
    }
    context->state = 1;
}
