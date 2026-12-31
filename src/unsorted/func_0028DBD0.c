#include "m2c_prelude.h"
#include "vector4.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

extern f32 D_004280AC, D_004280B0, D_00428434;
extern Vector4 D_0055EC00;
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

/* Draws the growing window: darkens the screen, then draws its background and its border. */
void func_0028DBD0(void)
{
    Vector4 color;
    Vector start = {0.0f, 0.0f, 10000.0f, 1.0f};
    Vector end = {D_004280AC, D_004280B0, 10000.0f, 1.0f};
    s32 state;
    u32 mode = update_gs_display_mode(0);
    f32 x, y, half_width, half_height;
    color.v[0] = 0.0f;
    color.v[1] = 0.0f;
    color.v[2] = 0.0f;
    color.v[3] = 0.75f * D_00428434;
    state = update_render_state_token_pair(0, 0x30000);
    func_00137930(0x900, &color, -1, 0x44, 0);
    append_two_projected_render_records(&start, &end);
    flush_render_packet_batch();
    update_render_state_token_pair(0, state);
    color = D_0055EC00;
    color.v[3] *= D_00428434;
    half_width = 270.0f * D_00428434;
    x = D_004280AC / 2.0f;
    half_height = 79.0f * D_00428434;
    y = D_004280B0 / 2.0f - 30.0f;
    start.x = x - half_width;
    end.x = x + half_width;
    start.y = y - half_height;
    end.y = y + half_height;
    start.z = 200.0f;
    end.z = 200.0f;
    func_00137930(0x900, &color, -1, 0x44, 0);
    append_two_projected_render_records(&start, &end);
    flush_render_packet_batch();
    brighten(&color.v[0]);
    brighten(&color.v[1]);
    brighten(&color.v[2]);
    start.x = D_004280AC / 2.0f - 270.0f * D_00428434;
    start.y = D_004280B0 / 2.0f - 30.0f - 79.0f * D_00428434;
    start.z = 150.0f;
    end.x = start.x;
    end.y = start.y + 158.0f * D_00428434;
    end.z = 150.0f;
    func_00136E80(1, 0x900, &color, 0x44);
    append_two_projected_render_records(&start, &end);
    start.x += 540.0f * D_00428434;
    end.x = start.x;
    append_two_projected_render_records(&end, &start);
    start.x -= 540.0f * D_00428434;
    func_00138610(&start);
    flush_render_packet_batch();
    update_gs_display_mode(mode);
}
