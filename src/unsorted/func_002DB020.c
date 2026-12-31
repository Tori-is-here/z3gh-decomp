#include "m2c_prelude.h"
typedef struct Vector { f32 x, y, z, w; } Vector;
typedef struct Point { f32 x, y; } Point;
extern f32 D_004280AC, D_004280B0;
extern u32 update_gs_display_mode(u32);
extern s32 update_render_state_token_pair(s32, u32);
extern void func_00137930(s32, void *, s32, u64, u64);
extern void append_two_projected_render_records(void *, void *);
extern void flush_render_packet_batch(void);
extern void func_00136E80(s32, s32, void *, s64);
extern void func_00138610(void *);
static inline void brighten(f32 *value)
{
    *value *= 2.0f;
    if (*value > 1.0f)
        *value = 1.0f;
}
void func_002DB020(Point *center, Point *size, f32 scale)
{
    Vector color;
    Vector start = {0.0f, 0.0f, 10000.0f, 1.0f};
    Vector end = {D_004280AC, D_004280B0, 10000.0f, 1.0f};
    s32 state;
    u32 mode = update_gs_display_mode(0);
    f32 width = size->x * scale;
    f32 height = size->y * scale;
    f32 half_width = 0.5f * width;
    f32 half_height = 0.5f * height;
    f32 x;
    f32 y;

    color.x = 0.0f;
    color.y = 0.0f;
    color.z = 0.0f;
    color.w = 0.75f * scale;
    state = update_render_state_token_pair(0, 0x30000);
    func_00137930(0x900, &color, -1, 0x44, 0);
    append_two_projected_render_records(&start, &end);
    flush_render_packet_batch();
    update_render_state_token_pair(0, state);
    color.x = 0.0f;
    color.y = 0.75f;
    color.z = 0.25f;
    color.w = 0.5f * scale;
    x = D_004280AC / 2.0f - center->x;
    y = D_004280B0 / 2.0f - center->y;
    start.x = x - half_width;
    end.x = half_width + x;
    start.y = y - half_height;
    end.y = half_height + y;
    start.z = 200.0f;
    end.z = 200.0f;
    func_00137930(0x900, &color, -1, 0x44, 0);
    append_two_projected_render_records(&start, &end);
    flush_render_packet_batch();
    brighten(&color.x);
    brighten(&color.y);
    brighten(&color.z);
    start.x = D_004280AC / 2.0f - center->x - half_width;
    end.x = start.x;
    start.z = 150.0f;
    end.z = 150.0f;
    start.y = D_004280B0 / 2.0f - center->y - half_height;
    end.y = start.y + height;
    func_00136E80(1, 0x900, &color, 0x44);
    append_two_projected_render_records(&start, &end);
    start.x += width;
    end.x = start.x;
    append_two_projected_render_records(&end, &start);
    start.x -= width;
    func_00138610(&start);
    flush_render_packet_batch();
    update_gs_display_mode(mode);
}
