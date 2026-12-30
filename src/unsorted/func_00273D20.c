#include "m2c_prelude.h"

void func_00271910(void);
void func_00273480(void);
void func_00273770(void);
s32 query_render_animation_mask(s32, f32);
extern f32 D_0042803C;
extern u8 *D_00428398;

void func_00273D20(void *arg0)
{
    u8 *b;
    func_00273770();
    func_00273480();
    b = D_00428398;
    if (query_render_animation_mask((*((s32 **)(*((u8 **)(b + 0x14)) + 0x1C)))[*((s32 *)(b + 0x40))],
                                    ((f32)(*((s32 *)(b + 0x48)))) * D_0042803C) != 0xFF) {
        return;
    }
    func_00271910();
    *((s32 *)(((u8 *)arg0) + 0x1C)) = 0;
}
