#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector4 {
    f32 x, y, z, w;
} Vector4;

extern void func_00137930(s32 flags, void *, void *, void *, void *);
extern void func_00138610(Vector4 *);
extern void flush_render_packet_batch(void);
extern void func_0012FD00(void);

static inline void vu_load(void *a)
{
    asm volatile {
        lqc2 vf1, 0(a)
    }
}

static inline void vu_add_values(void *dst, f32 z, f32 y, f32 x)
{
    u32 b, c, d;
    asm volatile {
        mfc1 b, x
        mfc1 c, y
        mfc1 d, z
        vmove.xyzw vf4, vf1
        qmtc2 b, vf1
        qmtc2 c, vf2
        qmtc2 d, vf3
        vaddx.x vf4, vf4, vf1x
        vaddx.y vf4, vf4, vf2x
        vaddx.z vf4, vf4, vf3x
        sqc2 vf4, 0(dst)
    }
}

/* Draws a black rectangle of 600 by 60 from a given corner. */
void func_002ABA80(Vector4 *position)
{
    Vector4 end, start, color;
    Vector4 *last;

    vu_copy(&start, position);
    last = &end;
    vu_load(position);
    vu_add_values(last, 0.0f, 60.0f, 600.0f);
    color.x = 0.0f;
    color.y = 0.0f;
    color.z = 0.0f;
    color.w = 1.0f;
    func_00137930(0x100, &color, NULL, NULL, NULL);
    func_00138610(&start);
    func_00138610(last);
    flush_render_packet_batch();
    func_0012FD00();
}
