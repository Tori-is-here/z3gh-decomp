#include "m2c_prelude.h"
#include "animation_hyper_mask_lookup.h"
#include "resource_action_selection.h"
extern u8 D_00541920[];
extern u32 lookup_animation_hyper_mode_mask();
static inline s32 q(const u8 *entry) { if (lookup_animation_hyper_mode_mask() & 0x80u) { return 0; } if (!((*((const f32 *) (entry + 0x48))) <= 0.0f)) return 0; return 1; }
s32 func_00239810(u8 *actor)
{
    u32 slot = *((u32 *)(actor + 0x1350));
    const u8 *entry = D_00541920 + slot * 0xc0u;
    if (*((const s8 *)(entry + 0x42)) == -1) {
        return try_enter_character_resource_action_mode_6(actor);
    }
    return q(entry);
}
