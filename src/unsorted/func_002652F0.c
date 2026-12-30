#include "m2c_prelude.h"
#include "vector4.h"
extern s32 update_render_state_token_pair(s32, u32);
extern void emit_tiled_quad_packet(f32, s32, Vector4 *, s32, u64, u64);
void func_002652F0(f32 alpha)
{
    Vector4 color = {1.0f, 1.0f, 1.0f, 0.0f};
    s32 previous;
    color.color.a = alpha;
    previous = update_render_state_token_pair(0, 0x30000);
    emit_tiled_quad_packet(0.0f, 0x900, &color, -1, 0x44, 0);
    update_render_state_token_pair(0, previous);
}
