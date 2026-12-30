#include "m2c_prelude.h"

void func_00273260(void);
void func_0026D430(void);
void func_0026D5A0(void);
s32 query_render_animation_mask(s32, f32);
extern f32 D_0042803C;
extern void *D_0042838C;

typedef struct RenderOwner {
    u8 pad[0x1C];
    s32 *render;
} RenderOwner;

void func_0026F450(void *arg0)
{
    RenderOwner *owner;
    s32 mask;
    func_0026D430();
    func_0026D5A0();
    mask = -1;
    owner = M2C_FIELD(D_0042838C, RenderOwner **, 0x24);
    mask &= query_render_animation_mask(owner->render[M2C_FIELD(D_0042838C, s32 *, 0xF0)],
                                        M2C_FIELD(D_0042838C, s32 *, 0xF8) * D_0042803C);
    mask &= query_render_animation_mask(owner->render[M2C_FIELD(D_0042838C, s32 *, 0x210)],
                                        M2C_FIELD(D_0042838C, s32 *, 0x218) * D_0042803C);
    if (mask != 0xFF) {
        return;
    }
    func_00273260();
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
}
