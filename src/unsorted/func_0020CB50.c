#include "m2c_prelude.h"

typedef struct Panel { f32 left, top, depth, unknown_0C; f32 right, bottom, unknown_18, unknown_1C; f32 colors[4][4]; u8 unknown_60[0x90]; } Panel;
extern Panel D_0051E290[];
extern void func_00137320(s32, s32, void *, s32, u64, u64);
extern void func_001383D0(f32 *, f32 *, f32 *, f32 *);
extern void flush_render_packet_batch(void);
void func_0020CB50(s32 index)
{
    Panel *panel = D_0051E290 + index;
    f32 (*colors)[4] = panel->colors;
    f32 points[4][4];

    points[0][0] = panel->left;
    points[0][1] = panel->top;
    points[0][2] = panel->depth;
    points[0][3] = 1.0f;
    points[1][0] = panel->right;
    points[1][1] = panel->top;
    points[1][2] = panel->depth;
    points[1][3] = 1.0f;
    points[2][0] = panel->left;
    points[2][1] = panel->bottom;
    points[2][2] = panel->depth;
    points[2][3] = 1.0f;
    points[3][0] = panel->right;
    points[3][1] = panel->bottom;
    points[3][2] = panel->depth;
    points[3][3] = 1.0f;
    func_00137320(1, 0x812, 0, -1, 0x44, 0);
    func_001383D0(points[0], colors[0], points[1], colors[1]);
    func_001383D0(points[2], colors[2], points[3], colors[3]);
    flush_render_packet_batch();
}
