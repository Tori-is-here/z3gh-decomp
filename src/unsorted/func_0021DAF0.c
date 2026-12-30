#include "m2c_prelude.h"
#include "vector4.h"
typedef struct Panel { u8 unknown_0000[0x1078]; s32 is_fading; u8 unknown_107C[4]; f32 time; f32 end; u8 unknown_1088[0x18]; Vector4 color; } Panel;
extern Panel *D_00427A04;
extern s32 D_00428278;
extern void func_0012FD00(void);
extern void queue_zbuf_register_update(u32, u32);
extern s32 update_render_state_token_pair(s32, u32);
extern void emit_tiled_quad_packet(f32, s32, Vector4 *, s32, u64, u64);
extern void push_render_state_record(const void *);
extern void load_default_render_state_record(s32);
static inline void draw_color(void)
{
    Vector4 color = {0.0f, 0.0f, 0.0f, 1.0f};
    emit_tiled_quad_packet(0.0f, 0x902, &color, -1, 0x48, 0);
}
static inline void draw_fade(void)
{
    Panel *panel = D_00427A04;
    if (panel->time >= panel->end)
        emit_tiled_quad_packet(0.0f, 0x902, &panel->color, -1, 0x44, 0);
}
void func_0021DAF0(void)
{
    Panel *panel = D_00427A04;
    func_0012FD00();
    queue_zbuf_register_update(2, 1);
    D_00428278 = update_render_state_token_pair(2, 0x30000);
    draw_color();
    update_render_state_token_pair(2, 0x33001);
    if (panel->is_fading != 0)
        draw_fade();
    push_render_state_record(0);
    load_default_render_state_record(0);
}
