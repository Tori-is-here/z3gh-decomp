#include "m2c_prelude.h"

M2C_UNK func_0027BC80();
M2C_UNK func_0027BF80();
s32 query_render_animation_mask(s32, f32);
extern f32 D_0042803C;
extern u8 *D_004283AC;

void func_0027DA30(u8 *arg0)
{
    u8 *render;
    u8 *state;
    s32 mask;
    *((s32 *)(D_004283AC + 0xA0)) += 1;
    *((s32 *)(D_004283AC + 0x100)) += 1;
    *((s32 *)(D_004283AC + 0x130)) += 1;
    *((s32 *)(D_004283AC + 0x190)) += 1;
    *((s32 *)(D_004283AC + 0xD0)) += 1;
    func_0027BF80();
    *((s32 *)(D_004283AC + 0x1C0)) += 1;
    *((s32 *)(D_004283AC + 0x220)) += 1;
    *((s32 *)(D_004283AC + 0x250)) += 1;
    *((s32 *)(D_004283AC + 0x1F0)) += 1;
    func_0027BC80();
    render = *((u8 **)(D_004283AC + 0x28));
    state = D_004283AC + 0x1B8;
    mask = -1;
    mask &= query_render_animation_mask(*((s32 *)(*((u8 **)(render + 0x1C)) + 0x54)),
                                        *((s32 *)(D_004283AC + 0x1C0)) * D_0042803C);
    mask &= query_render_animation_mask(*((s32 *)(*((u8 **)(render + 0x1C)) + 0x60)),
                                        *((s32 *)(state + 8)) * D_0042803C);
    mask &= query_render_animation_mask(*((s32 *)(*((u8 **)(render + 0x1C)) + 0x6C)),
                                        *((s32 *)(state + 8)) * D_0042803C);
    if (mask != 0xFF) {
        return;
    }
    (*((void (**)(u8 *))(arg0 + 0x48)))(arg0);
}
