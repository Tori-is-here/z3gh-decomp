#include "m2c_prelude.h"
s32 acquire_render_record_node(s32, float);
M2C_UNK set_resource_translation_context();
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
void func_002C9BA0(u8 *arg0)
{
    void *p;
    void *base;
    s32 t;
    u8 b;
    t = *((s32 *)(arg0 + 4));
    D_004282F8 = t;
    D_004282FC = 0;
    D_00428300 = 0x2000;
    set_resource_translation_context(t, 0x2000);
    D_00427EB8 = 0;
    p = *((void **)arg0);
    base = *((void **)(((u8 *)p) + 0x1C));
    *((s32 *)(arg0 + 12)) = acquire_render_record_node(*((s32 *)(((u8 *)base) + 8)), 0.0f);
    p = *((void **)arg0);
    base = *((void **)(((u8 *)p) + 0x1C));
    *((s32 *)(arg0 + 16)) = acquire_render_record_node(*((s32 *)(((u8 *)base) + 16)), 0.0f);
    p = *((void **)arg0);
    base = *((void **)(((u8 *)p) + 0x1C));
    *((s32 *)(arg0 + 20)) = acquire_render_record_node(*((s32 *)(((u8 *)base) + 24)), 0.0f);
    p = *((void **)arg0);
    base = *((void **)(((u8 *)p) + 0x1C));
    *((s32 *)(arg0 + 24)) = acquire_render_record_node(*((s32 *)(((u8 *)base) + 32)), 0.0f);
    p = *((void **)arg0);
    base = *((void **)(((u8 *)p) + 0x1C));
    *((s32 *)(arg0 + 28)) = acquire_render_record_node(*((s32 *)(((u8 *)base) + 48)), 0.0f);
    p = *((void **)arg0);
    base = *((void **)(((u8 *)p) + 0x1C));
    *((s32 *)(arg0 + 32)) = acquire_render_record_node(*((s32 *)(((u8 *)base) + 200)), 0.0f);
    p = *((void **)arg0);
    base = *((void **)(((u8 *)p) + 0x1C));
    *((s32 *)(arg0 + 36)) = acquire_render_record_node(*((s32 *)(((u8 *)base) + 168)), 0.0f);
    *((s32 *)(arg0 + 0x28)) = 0;
    p = *((void **)arg0);
    base = *((void **)(((u8 *)p) + 0x1C));
    *((s32 *)(arg0 + 44)) = acquire_render_record_node(*((s32 *)(((u8 *)base) + 40)), 0.0f);
    p = *((void **)arg0);
    base = *((void **)(((u8 *)p) + 0x1C));
    *((s32 *)(arg0 + 48)) = acquire_render_record_node(*((s32 *)(((u8 *)base) + 144)), 0.0f);
    b = *(arg0 + 0xC0);
    if (b) {
        p = *((void **)arg0);
        base = *((void **)(((u8 *)p) + 0x1C));
        *((s32 *)(arg0 + 0x34)) = acquire_render_record_node(*((s32 *)(((u8 *)base) + 0x68)), 0.0f);
    } else {
        *((s32 *)(arg0 + 0x34)) = 0;
    }
    b = *(arg0 + 0xC0);
    if (b < *(arg0 + 0xC2) || b < 2) {
        p = *((void **)arg0);
        base = *((void **)(((u8 *)p) + 0x1C));
        *((s32 *)(arg0 + 0x38)) = acquire_render_record_node(*((s32 *)(((u8 *)base) + 0x6C)), 0.0f);
    } else {
        *((s32 *)(arg0 + 0x38)) = 0;
    }
    p = *((void **)arg0);
    base = *((void **)(((u8 *)p) + 0x1C));
    *((s32 *)(arg0 + 0xAC)) = acquire_render_record_node(*((s32 *)(((u8 *)base) + 0x1F4)), 0.0f);
    *((f32 *)(arg0 + 0xB0)) = 5.0f;
}
