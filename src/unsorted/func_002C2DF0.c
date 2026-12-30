#include "m2c_prelude.h"
#include "vector4.h"
extern void emit_tiled_quad_packet(f32, s32, Vector4 *, s32, u64, u64);
void func_002C2DF0(void)
{
    Vector4 color = {0.0f, 0.0f, 0.0f, 0.5f};
    emit_tiled_quad_packet(600.0f, 0x900, &color, -1, 0x44, 0);
}
