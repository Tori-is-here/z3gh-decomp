#include "m2c_prelude.h"

void func_001F3600(s32, s32);
void func_0026F9A0(void);
void func_0026FAE0(void);
s32 query_render_animation_mask(s32, f32);
extern f32 D_0042803C;
extern void *D_0042838C;

typedef struct RenderOwner {
    u8 pad[0x1C];
    void *render;
} RenderOwner;

void func_00270F80(void *arg0)
{
    s32 mask;
    RenderOwner *temp_s2;
    func_0026F9A0();
    func_0026FAE0();
    mask = -1;
    temp_s2 = M2C_FIELD(D_0042838C, RenderOwner **, 0x24);
    mask &= query_render_animation_mask(M2C_FIELD(temp_s2->render, s32 *, 0x68),
                                        ((f32)M2C_FIELD(D_0042838C, s32 *, 0xC8)) * D_0042803C);
    mask &= query_render_animation_mask(M2C_FIELD(temp_s2->render, s32 *, 0x1C),
                                        ((f32)M2C_FIELD(D_0042838C, s32 *, 0x98)) * D_0042803C);
    if (mask != 0xFF) {
        return;
    }
    func_001F3600(-1, 0);
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
}
