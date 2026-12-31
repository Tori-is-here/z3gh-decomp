#include "m2c_prelude.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

extern f32 D_004284AC;
extern void func_00134600(f32 *, s32);
extern void func_00137930(s32, Vector *, s32, u64, u64);
extern void func_00138290(Vector *, Vector *);
extern void flush_render_packet_batch(void);

void func_002AF3E0(void)
{
    Vector start;
    Vector end;
    Vector color;

    func_00134600(0, 0);
    color.x = 0.0f;
    color.y = 0.0f;
    color.z = 0.0f;
    color.w = D_004284AC;
    start.x = 0.0f;
    start.y = 0.0f;
    start.z = 10.0f;
    end.x = 600.0f;
    end.y = 450.0f;
    end.z = start.z;
    func_00137930(0x802, &color, -1, 0x44, 0);
    func_00138290(&start, &color);
    func_00138290(&end, &color);
    flush_render_packet_batch();
}
