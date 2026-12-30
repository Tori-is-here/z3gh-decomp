#include "m2c_prelude.h"
M2C_UNK func_002778B0();
s32 func_00277B20();
M2C_UNK func_002787C0();
M2C_UNK func_00278AC0();
M2C_UNK func_00289150();
M2C_UNK func_00289280();
s32 query_render_animation_mask(s32, f32);
extern f32 D_0042803C;
extern u8 *D_004283A8;
extern u8 D_old_0059CA9D[];
extern void func_002794E0();

void func_00279640(u8 *arg0)
{
    u8 *render;
    u8 *state;
    s32 mask;
    u8 *object;
    void (*callback)();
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
        object = ((u8 **)(D_004283A8 + 0x1C0))[*((s32 *)(D_004283A8 + 0x68))];
        func_00289280(0x3220, *((s32 *)(object + 4)), 0, 0x11403000);
        func_00289150(*((s32 *)(D_004283A8 + 0x78)));
        func_002778B0(object, func_00277B20(7, *((s32 *)(D_004283A8 + 0x58)), 1));
        callback = &func_002794E0;
        *((void (**)())(arg0 + 0x1C)) = (callback == 0) ? (0) : (callback);
    }
}
