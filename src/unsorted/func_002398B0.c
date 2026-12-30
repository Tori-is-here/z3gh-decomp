#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of func_002398B0 (.L00235B50). */

s32 update_character_resource_action_mode();
extern u8 *D_00428160;
extern u8 D_00541920[];

static inline s32 q(u8 *e) { f32 f = *((f32 *) (e + 0x48)); s8 c; if (!(f <= 0.0f)) { f -= *((f32 *) (((s8 *) D_00428160) + 0x8930)); *((f32 *) (e + 0x48)) = f; if (!(f <= 0.0f)) { return 1; } *((f32 *) (e + 0x48)) = 0.0f; } c = *(*((s8 **) (e + 0x44))); if (c == 0x2F || c == 0x53) { return 1; } return 0; }
s32 func_002398B0(u8 *arg0)
{
    s32 temp_a2;
    u8 *temp_a1;
    temp_a2 = *((s32 *)(arg0 + 0x1350));
    temp_a1 = D_00541920 + temp_a2 * 0xC0;
    if (*((s8 *)(temp_a1 + 0x42)) == -1) {
        return update_character_resource_action_mode(arg0);
    }
    return q(temp_a1);
}
