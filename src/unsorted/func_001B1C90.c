#include "m2c_prelude.h"
#include "vector4.h"
typedef struct Scene { u8 unknown_0000[0x8938]; s32 is_visible; u8 unknown_893C[0x79]; s8 is_hidden; } Scene;
extern Scene *g_render_data_base;
extern void func_0012FD00(void);
extern void queue_zbuf_register_update(u32, u32);
extern void emit_tiled_quad_packet(f32, s32, Vector4 *, s32, u64, u64);
void func_001B1C90(void)
{
    if (g_render_data_base->is_hidden == 1)
        return;
    if (g_render_data_base->is_visible == 0) {
        Vector4 color = {0.0f, 0.0f, 0.0f, 0.4f};
        queue_zbuf_register_update(2, 1);
        emit_tiled_quad_packet(0.0f, 0x900, &color, -1, 0x44, 0);
        queue_zbuf_register_update(2, 0);
    }
    func_0012FD00();
}
