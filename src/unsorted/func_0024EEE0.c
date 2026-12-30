#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Params { u8 unknown_00[0x50]; f32 speed; u8 unknown_54[0x8C]; s16 kind; } Params;
typedef struct Effect { f32 timer; s16 flags; u8 *owner; Params *params; u8 unknown_10[16]; f32 position[4]; f32 velocity[4]; u8 unknown_40[4]; f32 phase; u8 *resource; u8 *resource2; } Effect;
extern u8 *D_00427A64, *D_00427A5C, *g_render_data_base;
extern s8 D_00428074;
extern void set_character_render_scalar_disabled(void *);
extern void func_0020BA90(void *);
extern void func_0020B650(void *);
static inline f32 frame_step(void)
{
    if (g_render_data_base != 0)
        return *(f32 *)(g_render_data_base + 0x8930);
    return D_00428074 != 3 ? 1.0f : 1.2f;
}
static inline s32 is_busy(void)
{
    if (g_render_data_base)
        return *(s16 *)(g_render_data_base + 0x8984);
    return 0;
}
static inline s32 can_start(Params *params)
{
    if (is_busy() && (params->kind == 3 || params->kind == 4))
        return 0;
    return 1;
}
static inline void advance_resource(u8 **resource)
{
    if (*resource) {
        func_0020B650(*resource);
        if (*(s32 *)(*resource + 0x38) < 0)
            *resource = 0;
    }
}
s32 func_0024EEE0(Effect *effect)
{
    u8 *owner = effect->owner;
    Params *params = effect->params;
    u8 *side = D_00427A5C + *(s32 *)(owner + 0x1350) * 0x480;
    s32 start = 1;
    if (effect->flags & 0x8000)
        return start;
    if (!(effect->flags & 0x4000)) {
        if (effect->timer <= 12.0f || (effect->flags & 0x2000) || *(s32 *)(side + 0x24) == -1) {
            if (is_busy() && (params->kind == 3 || params->kind == 4))
                start = 0;
            if (start) {
                set_character_render_scalar_disabled(owner);
                if (effect->resource)
                    func_0020BA90(effect->resource);
                effect->timer = 12.0f;
                effect->flags |= 0x4000;
            }
        }
    }
    if (!(*(s16 *)(D_00427A64 + 0x80) & 0x80)) {
        effect->timer -= frame_step();
        if (effect->timer < 0.0f) {
            effect->timer = 0.0f;
            effect->flags |= 0x8000;
        }
    }
    if (effect->flags & 0x1000)
        vu_add(effect->position, effect->position, effect->velocity);
    effect->phase += params->speed;
    if (effect->phase > 1.0f)
        effect->phase -= 1.0f;
    if (effect->phase < 0.0f)
        effect->phase += 1.0f;
    advance_resource(&effect->resource);
    advance_resource(&effect->resource2);
    return 0;
}
