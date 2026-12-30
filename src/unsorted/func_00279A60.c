#include "m2c_prelude.h"
#include "task_callback.h"
void func_002787C0();
void func_00278AC0();
s32 query_render_animation_mask(s32, f32);
extern f32 D_0042803C;
extern u8 *D_004283A8;
extern void func_00279C40();

void func_00279A60(u8 *arg0)
{
    u8 *render;
    u8 *state;
    s32 mask;
    *((s32 *)(D_004283A8 + 0x1DC)) += 1;
    *((s32 *)(D_004283A8 + 0x20c)) += 1;
    *((s32 *)(D_004283A8 + 0x23c)) += 1;
    *((s32 *)(D_004283A8 + 0x26c)) += 1;
    *((s32 *)(D_004283A8 + 0x29c)) += 1;
    *((s32 *)(D_004283A8 + 0x2CC)) += 1;
    *((s32 *)(D_004283A8 + 0x3BC)) += 1;
    func_00278AC0();
    *((s32 *)(D_004283A8 + 0x2FC)) += 1;
    *((s32 *)(D_004283A8 + 0x32c)) += 1;
    *((s32 *)(D_004283A8 + 0x35c)) += 1;
    *((s32 *)(D_004283A8 + 0x38c)) += 1;
    func_002787C0();
    mask = -1;
    render = *((u8 **)(D_004283A8 + 0x28));
    state = D_004283A8 + 0x2F4;
    mask &= query_render_animation_mask((*((s32 **)(render + 0x1C)))[*((s32 *)(D_004283A8 + 0x304))],
                                        *((s32 *)(D_004283A8 + 0x2FC)) * D_0042803C);
    mask &= query_render_animation_mask((*((s32 **)(render + 0x1C)))[*((s32 *)(state + 0x14))],
                                        *((s32 *)(state + 8)) * D_0042803C);
    mask &= query_render_animation_mask((*((s32 **)(render + 0x1C)))[*((s32 *)(D_004283A8 + 0x324))],
                                        *((s32 *)(D_004283A8 + 0x32c)) * D_0042803C);
    mask &= query_render_animation_mask((*((s32 **)(render + 0x1C)))[*((s32 *)(D_004283A8 + 0x354))],
                                        *((s32 *)(D_004283A8 + 0x35c)) * D_0042803C);
    if (mask == 0xFF) {
        set_task_callback(arg0, func_00279C40);
    }
}
