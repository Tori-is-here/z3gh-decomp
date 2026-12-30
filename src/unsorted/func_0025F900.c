#include "m2c_prelude.h"

typedef struct PanelCoordinates {
    u8 unknown_00[0x3c];
    f32 y, x;
} PanelCoordinates;

extern void *g_render_data_base;
extern u8 *D_00543278[];
extern s32 func_0025F450(u32);

s32 func_0025F900(void *unused, u8 *message)
{
    const s32 *packet = *(const s32 **)(message + 0x2c);
    s32 x;
    s32 y;
    const u8 *work = *(const u8 **)((const u8 *)g_render_data_base + 0x8974);
    PanelCoordinates *panel;
    x = packet[0];
    y = packet[1];
    func_0025F450(*(const u32 *)(work + 0x1350));
    panel = (PanelCoordinates *)D_00543278[0];
    if (panel != 0) {
        panel->y = (f32)y;
        panel->x = (f32)x;
    }
    return 1;
}
