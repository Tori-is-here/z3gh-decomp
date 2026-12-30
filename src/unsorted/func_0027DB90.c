#include "m2c_prelude.h"
#include "task_callback.h"
M2C_UNK func_0027BC80();
M2C_UNK func_0027BF80();
s32 query_render_animation_mask(s32, f32);
extern f32 D_0042803C;
extern u8 *D_004283AC;
extern void func_0027DCF0();

void func_0027DB90(u8 *arg0)
{
    u8 *render;
    u8 *state;
    s32 mask;
    *((s32 *)(D_004283AC + 0xA0)) += 1;
    *((s32 *)(D_004283AC + 0x100)) += 1;
    *((s32 *)(D_004283AC + 0x130)) += 1;
    *((s32 *)(D_004283AC + 0x190)) += 1;
    *((s32 *)(D_004283AC + 0xD0)) += 1;
    func_0027BF80(arg0);
    *((s32 *)(D_004283AC + 0x1C0)) += 1;
    *((s32 *)(D_004283AC + 0x220)) += 1;
    *((s32 *)(D_004283AC + 0x250)) += 1;
    *((s32 *)(D_004283AC + 0x1F0)) += 1;
    func_0027BC80();
    render = *((u8 **)(D_004283AC + 0x28));
    state = D_004283AC + 0x1B8;
    mask = -1;
    mask &= query_render_animation_mask((*((s32 **)(render + 0x1C)))[0x4C / 4],
                                        *((s32 *)(D_004283AC + 0x1C0)) * D_0042803C);
    mask &= query_render_animation_mask((*((s32 **)(render + 0x1C)))[0x5C / 4],
                                        *((s32 *)(state + 8)) * D_0042803C);
    mask &= query_render_animation_mask((*((s32 **)(render + 0x1C)))[0x68 / 4],
                                        *((s32 *)(state + 8)) * D_0042803C);
    if (mask == 0xFF) {
        set_task_callback(arg0, func_0027DCF0);
    }
}
