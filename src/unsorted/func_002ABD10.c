#include "m2c_prelude.h"
#include "vector4.h"

extern f32 D_004280BC;
extern f32 D_004280C0;
extern void flush_render_packet_batch(void);
extern void func_00137930(s32, f32 *, s32, u64, u64);
extern void func_00138290(void *, f32 *);

/* Draws one rectangle in a single color, from the corner at 0, 0 to the one in the
 * two globals, at the given depth. */
void func_002ABD10(f32 *color, f32 depth)
{
    Vector4 positions[2];
    Vector4 colors[2];
    s32 i;
    f32 red = color[0];
    f32 green = color[1];
    f32 blue = color[2];
    f32 alpha = color[3];

    positions[0].v[0] = 0.0f;
    positions[0].v[1] = 0.0f;
    positions[0].v[2] = depth;
    positions[1].v[0] = D_004280BC;
    positions[1].v[1] = D_004280C0;
    positions[1].v[2] = depth;
    for (i = 0; i < 2; i++) {
        colors[i].v[0] = red;
        colors[i].v[1] = green;
        colors[i].v[2] = blue;
        colors[i].v[3] = alpha;
    }
    func_00137930(0x20001800, 0, -1, 0x44, 0);
    for (i = 0; i < 2; i++)
        func_00138290(&positions[i], colors[i].v);
    flush_render_packet_batch();
}
