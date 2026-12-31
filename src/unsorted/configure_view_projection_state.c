#include "m2c_prelude.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Pair {
    f32 x, y;
} Pair;

typedef struct Projection {
    Vector screen;
    f32 scale_x, scale_y;
    f32 center_x, center_y;
    f32 near_plane, far_plane;
    f32 near_depth, far_depth;
    f32 angle_x, angle_y, radius;
    f32 distance;
    f32 depth_scale, depth_offset;
    Pair unknown_48;
    f32 half_width, half_height;
    Pair unknown_58;
} Projection;

extern f32 D_00434550[4][4], D_00434590[4][4], D_004125D0[4][4];
extern Projection D_004346C0;
extern s8 D_00428078;
extern u32 D_00428094, D_00428098;
extern s32 D_00428118, D_0042811C;
extern f32 D_00428120, D_00428124;
extern void fill_default_view_projection_parameters(Projection *);
extern void *memset(void *, s32, u32);
extern void push_vu_register_state(const void *);
extern void transform_vectors_with_vu_matrix(f32 (*)[4]);
extern void pop_vu_register_states(s32);

static inline f32 absolute(f32 value)
{
    f32 result;

    asm volatile { abs.s result, value }
    return result;
}

static inline f32 get_length(f32 a, f32 b)
{
    f32 value = a + b;

    asm volatile { sqrt.s value, value }
    return value;
}

void configure_view_projection_state(Projection *view, f32 width, f32 height)
{
    f32 matrix[4][4];
    Projection defaults;
    f32 screen[4][4];
    f32 depth_scale, depth_offset, left, top, scale_x, scale_y;

    if (view == NULL) {
        fill_default_view_projection_parameters(&defaults);
        view = &defaults;
    }
    scale_x = view->scale_x;
    scale_y = D_00428078 ? 0.5f * view->scale_y : view->scale_y;
    left = view->screen.x * view->near_plane / view->distance;
    top = view->screen.y * view->near_plane / view->distance;
    depth_offset = (view->near_depth * view->far_plane - view->far_depth * view->near_plane) /
                   (view->far_plane - view->near_plane);
    depth_scale = view->far_plane * view->near_plane * (view->far_depth - view->near_depth) /
                  (view->far_plane - view->near_plane);
    view->depth_scale = depth_scale;
    view->depth_offset = depth_offset;
    {
        f32 size, extent, x, y;

        if (width <= 0.0f) {
            x = view->screen.x;
            y = view->screen.y;
            extent = (absolute(view->center_x - 2048.0f) + D_00428094 / 2.0f);
            size = extent / scale_x;
            if (x > size)
                x = size;
            extent = (absolute(view->center_y - 2048.0f) + D_00428098 / 2.0f);
            size = extent / scale_y;
            if (y > size)
                y = size;
        } else {
            x = width / scale_x;
            y = height / scale_y;
        }
        view->angle_x = view->distance / x;
        view->angle_y = view->distance / y;
        size = x * view->near_plane / view->distance;

        x = get_length(size * size, view->near_plane * view->near_plane) / size;
        size = y * view->near_plane / view->distance;
        y = get_length(size * size, view->near_plane * view->near_plane) / size;
        view->radius = y > x ? y : x;
    }
    view->half_width = 0.5f * (view->distance * scale_x);
    view->half_height = 0.5f * (view->distance * scale_y);
    view->unknown_58.x = 0.0f;
    view->unknown_58.y = 0.0f;

    memset(D_00434550, 0, sizeof(D_00434550));
    D_00434550[0][0] = view->distance;
    D_00434550[1][1] = view->distance;
    D_00434550[2][3] = 1.0f;
    D_00434550[3][2] = 1.0f;
    memset(matrix, 0, sizeof(matrix));
    matrix[0][0] = scale_x;
    matrix[1][1] = scale_y;
    matrix[2][2] = depth_scale;
    matrix[3][0] = view->center_x;
    matrix[3][1] = view->center_y;
    matrix[3][2] = depth_offset;
    matrix[3][3] = 1.0f;
    push_vu_register_state(matrix);
    transform_vectors_with_vu_matrix(D_00434550);
    {
        void *dst = D_00434550;

        asm volatile {
            sqc2 vf28, 0(dst)
            sqc2 vf29, 0x10(dst)
            sqc2 vf30, 0x20(dst)
            sqc2 vf31, 0x30(dst)
        }
    }
    pop_vu_register_states(1);

    memset(D_00434590, 0, sizeof(D_00434590));
    D_00434590[0][0] = view->near_plane / left;
    D_00434590[1][1] = view->near_plane / top;
    D_00434590[2][2] = (view->far_plane + view->near_plane) / (view->far_plane - view->near_plane);
    D_00434590[2][3] = 1.0f;
    D_00434590[3][2] = -2.0f * view->far_plane * view->near_plane / (view->far_plane - view->near_plane);

    memset(D_004125D0, 0, sizeof(D_004125D0));
    D_004125D0[0][0] = view->distance * (left * scale_x) / view->near_plane;
    D_004125D0[1][1] = view->distance * (top * scale_y) / view->near_plane;
    D_004125D0[2][2] = 0.5f * (view->near_depth - view->far_depth);
    D_004125D0[3][0] = view->center_x;
    D_004125D0[3][1] = view->center_y;
    D_004125D0[3][2] = 0.5f * (view->near_depth + view->far_depth);
    D_004125D0[3][3] = 1.0f;

    D_004346C0.screen = view->screen;
    D_004346C0.scale_x = view->scale_x;
    D_004346C0.scale_y = view->scale_y;
    D_004346C0.center_x = view->center_x;
    D_004346C0.center_y = view->center_y;
    D_004346C0.near_plane = view->near_plane;
    D_004346C0.far_plane = view->far_plane;
    D_004346C0.near_depth = view->near_depth;
    D_004346C0.far_depth = view->far_depth;
    D_004346C0.angle_x = view->angle_x;
    D_004346C0.angle_y = view->angle_y;
    D_004346C0.radius = view->radius;
    D_004346C0.distance = view->distance;
    D_004346C0.depth_scale = view->depth_scale;
    D_004346C0.depth_offset = view->depth_offset;
    D_004346C0.unknown_48 = view->unknown_48;
    D_004346C0.half_width = view->half_width;
    D_004346C0.half_height = view->half_height;
    D_004346C0.unknown_58 = view->unknown_58;

    screen[0][0] = D_00428120;
    screen[0][1] = D_00428124;
    screen[0][2] = D_004346C0.depth_scale;
    screen[0][3] = D_004346C0.near_depth;
    screen[1][0] = D_00428118;
    screen[1][1] = D_0042811C;
    screen[1][2] = D_004346C0.depth_offset;
    screen[1][3] = D_004346C0.far_depth;
    {
        void *src = screen;

        asm volatile {
            lqc2 vf20, 0(src)
            lqc2 vf21, 0x10(src)
        }
    }
}
