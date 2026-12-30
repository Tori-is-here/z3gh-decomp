#include "m2c_prelude.h"

void func_002716E0(void);
void func_00276EA0(void);
void func_0027EFA0(s32, s32);
s32 query_render_animation_mask(s32, f32);
extern f32 D_0042803C;
extern void *D_0042839C;

void func_002766C0(void *arg0)
{
    s32 mask = -1;
    s32 *tbl = *((s32 **)(((s8 *)(*((void **)(((s8 *)D_0042839C) + 0x20)))) + 0x1C));
    f32 scale = ((f32)(*((s32 *)(((s8 *)D_0042839C) + 0x7C)))) * D_0042803C;
    mask &= query_render_animation_mask(tbl[(s32)(*((s32 *)(((s8 *)D_0042839C) + 0x74)))], scale);
    if (mask != 0xFF) {
        return;
    }
    switch (*((s32 *)(((s8 *)D_0042839C) + 0x40))) {
    case 0:
        func_002716E0();
        *((s32 *)(((s8 *)arg0) + 0x1C)) = 0;
        break;

    case 1:
        func_0027EFA0(*((s32 *)(((s8 *)D_0042839C) + 0x4C)), *((s32 *)(((s8 *)D_0042839C) + 0x48)));
        func_00276EA0();
        break;
    }
}
