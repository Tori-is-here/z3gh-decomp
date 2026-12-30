#include "m2c_prelude.h"

s32 query_render_animation_mask(s32, f32);
void retire_tcb_record(s32);
extern f32 D_0042803C;
extern u8 *D_00428554;

void func_0030B620(s32 arg0)
{
    s32 *cnt;
    u8 *render;
    s32 mask;
    render = *((u8 **)(D_00428554 + 0x30));
    cnt = (s32 *)(D_00428554 + 0x10C);
    mask = -1;
    mask &= query_render_animation_mask(*((s32 *)(*((u8 **)(render + 0x1C)) + 0x6C)),
                                        *((s32 *)(D_00428554 + 0x114)) * D_0042803C);
    mask &= query_render_animation_mask(*((s32 *)(*((u8 **)(0x1C + render)) + 0x18)), cnt[2] * D_0042803C);
    mask &= query_render_animation_mask(*((s32 *)(*((u8 **)(render + 0x1C)) + 0x84)), cnt[2] * D_0042803C);
    if (mask == 0xFF) {
        retire_tcb_record(arg0);
    }
    cnt[2] = cnt[2] + 1;
}
