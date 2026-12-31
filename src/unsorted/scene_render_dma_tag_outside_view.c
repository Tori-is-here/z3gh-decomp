#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Bounds {
    s32 flags;
    u8 unknown_04[0xC];
    f32 center[3];
    f32 radius;
} Bounds;

typedef struct Camera {
    f32 matrix[4][4];
    u8 unknown_40[0x50];
    f32 radius_x;
    f32 radius_y;
    f32 width;
    f32 height;
} Camera;

typedef struct Vector4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vector4;

extern u8 D_00412490[];
extern Camera *D_00428234;
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);

static inline void transform_twice(void *dst, void *a)
{
    asm volatile {
        lqc2 vf1, 0(a)
        vmulax.xyzw ACC, vf28, vf1x
        vmadday.xyzw ACC, vf29, vf1y
        vmaddaz.xyzw ACC, vf30, vf1z
        vmaddw.xyzw vf1, vf31, vf0w
    }

    vu_load_transform(D_00428234);
    asm volatile {

        vmulax.xyzw ACC, vf28, vf1x
        vmadday.xyzw ACC, vf29, vf1y
        vmaddaz.xyzw ACC, vf30, vf1z
        vmaddw.xyzw vf1, vf31, vf0w
        sqc2 vf1, 0(dst)
    }
}

/* Tells if an object is outside the view of the camera. */
s32 scene_render_dma_tag_outside_view(Bounds *bounds)
{
    Vector4 center;
    Camera *camera;
    f32 radius;
    f32 left, right, bottom, top, width, height, min_x, min_y, radius_x, radius_y;

    if (bounds->flags < 0)
        return 1;
    if (bounds->flags & 0x1800)
        return 1;
    push_vu_register_state(D_00412490);
    transform_twice(&center, bounds->center);
    pop_vu_register_states(1);
    camera = D_00428234;
    radius = bounds->radius;
    radius_x = radius * camera->radius_x;
    radius_y = radius * camera->radius_y;
    left = center.x - radius_x;
    right = center.x + radius_x;
    bottom = center.y - radius_y;
    top = center.y + radius_y;
    width = 0.5f * camera->width;
    height = 0.5f * camera->height;
    min_x = -width;
    min_y = -height;
    if (center.z > radius || right < min_x || left > width || top < min_y || bottom > height)
        return 1;
    return 0;
}
