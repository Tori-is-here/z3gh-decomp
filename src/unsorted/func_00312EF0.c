#include "m2c_prelude.h"
#include "vector4.h"

typedef struct Position {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Position;

typedef struct Chart {
    u8 unknown_00[0x16];
    u8 stats[7];
    u8 unknown_1D[0x17];
    f32 x;
    f32 y;
    f32 size;
} Chart;

extern void func_00137320(s32, s32, Vector4 *, s32, u64, u64);
extern void func_00136E80(s32, s32, Vector4 *, u64);
extern void func_00138610(Position *);
extern void flush_render_packet_batch(void);
extern f32 func_0012F190(s32);
extern f32 func_0012F140(s32);

void func_00312EF0(Chart *chart)
{
    Position center = {chart->x, chart->y, 10.0f, 1.0f};
    s32 angle = 0xC000;
    Position points[7];
    Vector4 fill = {0.4f, 1.0f, 0.6f, 0.2f};
    Vector4 line = {0.5f, 1.0f, 0.7f, 1.0f};
    s32 i;
    func_00137320(2, 0x900, &fill, -1, 0x44, 5);
    func_00138610(&center);
    for (i = 0; i < 7; i++) {
        points[i].x = chart->x + chart->size * (u32)chart->stats[i] / 20.0f * func_0012F190(angle);
        points[i].y = chart->y + chart->size * (u32)chart->stats[i] / 20.0f * func_0012F140(angle);
        points[i].z = 1.0f;
        points[i].w = 1.0f;
        func_00138610(&points[i]);
        angle += 0x10000 / 7;
    }
    func_00138610(&points[0]);
    flush_render_packet_batch();
    func_00136E80(1, 0x100, &line, 0x44);
    for (i = 0; i < 7; i++)
        func_00138610(&points[i]);
    func_00138610(&points[0]);
    flush_render_packet_batch();
}
