#include "m2c_prelude.h"
#include "vector4.h"
typedef struct Position { f32 x; f32 y; f32 z; f32 w; } Position;
extern s32 D_0042805C;
extern f32 D_004280AC;
extern f32 D_004280B0;
extern f32 D_0042808C;
extern f32 D_00428090;
extern s32 update_gs_display_mode(s32);
extern void func_00137930(s32, Vector4 *, s32, u64, u64);
extern void append_vu_render_record(Position *, Position *);
extern void flush_render_packet_batch(void);
static inline s32 begin_draw(void)
{
    s32 display = D_0042805C;

    if (display & 7)
        update_gs_display_mode(1);
    return display;
}
static inline void end_draw(s32 display)
{
    if (display & 7)
        update_gs_display_mode(display);
}
void func_002D7DD0(Vector4 *color, f32 width, f32 height)
{
    Position corners[2] = {{0.0f, 0.0f, 0.0f, 1.0f}, {D_004280AC, D_004280B0, 0.0f, 1.0f}};
    Position coordinates[2] = {{0.5f, 0.5f, 1.0f, 1.0f}, {0.0f, 0.0f, 1.0f, 1.0f}};
    Vector4 white = {1.0f, 1.0f, 1.0f, 1.0f};
    s32 flags = 0;
    s32 blend = 0;
    s32 display;

    if (color == 0) {
        color = &white;
    } else {
        flags = 0x800;
        blend = 0x44;
    }
    if (width == 0.0f)
        width = D_0042808C;
    if (height == 0.0f)
        height = D_00428090;
    coordinates[1].x = 0.5f + width;
    coordinates[1].y = 0.5f + height;
    coordinates[1].z = 1.0f;
    coordinates[1].w = 1.0f;
    display = begin_draw();
    func_00137930(flags | 0x40000126, color, -1, blend, 0);
    append_vu_render_record(&corners[0], &coordinates[0]);
    append_vu_render_record(&corners[1], &coordinates[1]);
    flush_render_packet_batch();
    end_draw(display);
}
