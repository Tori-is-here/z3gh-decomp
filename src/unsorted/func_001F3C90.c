#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Look { f32 position[4]; f32 target[4]; } Look;
typedef struct Data { u8 unknown_0000[0x264]; Look *look; } Data;
typedef struct Rect { f32 x; f32 y; f32 width; f32 height; } Rect;
typedef struct Work { u8 unknown_00[0x10]; f32 x; f32 y; f32 depth; f32 scale; f32 *position; f32 visibility; s32 unknown_28; f32 facing; } Work;
extern Data *g_render_data_base;
extern u8 D_00412510[];
extern f32 D_0042808C, D_00428090;
extern f32 dot_product_xyz(const void *, const void *);
extern void save_vu_matrix_and_load_optional(const void *);
extern void scale_vector4(f32, void *, const void *);
extern void *memset(void *, s32, u32);
extern void FlushCache_0010A4E0(s32);
extern void func_00130630(void *, s32, void *, s32);
static inline void vu_offset_back(void *vector, f32 z, f32 x, f32 y, f32 w)
{
    u32 a;
    u32 b;
    u32 c;
    u32 d;

    asm volatile {
        mfc1 a, x
        mfc1 b, y
        mfc1 c, z
        mfc1 d, w
        lqc2 vf5, 0(vector)
        qmtc2 a, vf1
        qmtc2 b, vf2
        qmtc2 c, vf3
        qmtc2 d, vf4
        vsubx.x vf5, vf5, vf1x
        vsubx.y vf5, vf5, vf2x
        vsubx.z vf5, vf5, vf3x
        vsubx.w vf5, vf5, vf4x
        sqc2 vf5, 0(vector)
    }
}
void func_001F3C90(u8 *task)
{
    Work *work = (Work *)(task + 0x30);
    f32 to_light[4];
    f32 forward[4];
    u32 pixels[64];
    Look *look = g_render_data_base->look;
    f32 depth;
    u32 *pixel;
    s32 y;
    s32 x;

    vu_subtract(to_light, work->position, look->position);
    vu_subtract(forward, look->target, look->position);
    work->facing = dot_product_xyz(to_light, forward);
    if (work->facing < 0.0f) {
        work->depth = -1.0f;
        return;
    }
    save_vu_matrix_and_load_optional(D_00412510);
    vu_transform_point(&work->x, work->position);
    vu_restore_transform();
    scale_vector4(1.0f / work->scale, &work->x, &work->x);
    depth = work->depth;
    vu_offset_back(&work->x, 0.0f, 2048.0f - D_0042808C / 2.0f, 2048.0f - D_00428090 / 2.0f, work->scale - 1.0f);
    if (work->depth < 0.0f) {
        work->depth = -1.0f;
        return;
    }
    if (work->x < -8.0f) {
        work->depth = -1.0f;
        return;
    }
    if (work->y < -20.0f) {
        work->depth = -1.0f;
        return;
    }
    if (work->x > 8.0f + D_0042808C) {
        work->depth = -1.0f;
        return;
    }
    if (work->y > 20.0f + D_00428090) {
        work->depth = -1.0f;
        return;
    }
    memset(pixels, 0, sizeof(pixels));
    {
        Rect area = {work->x - 4.0f, work->y - 4.0f, 8.0f, 8.0f};

        FlushCache_0010A4E0(0);
        func_00130630(pixels, 2, &area, 1);
    }
    work->visibility = 1.0f;
    pixel = pixels;
    for (y = 0; y < 8; y++) {
        for (x = 0; x < 8; x++) {
            *pixel &= 0xFFFFFF;
            if (depth < (f32)*pixel)
                work->visibility -= 0.02f;
            pixel++;
        }
    }
    if (work->visibility < 0.0f)
        work->depth = -1.0f;
}
