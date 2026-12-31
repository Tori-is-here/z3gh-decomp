#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Style {
    u8 unknown_00[0x48];
    f32 width, end_width;
    u8 unknown_50[4];
    f32 height, end_height;
    u8 unknown_5C[0x48];
    f32 range;
} Style;

typedef struct Trail {
    Style *style;
    u8 unknown_04[4];
    Vector *eye;
    u8 unknown_0C[0x20];
    f32 scale;
    u8 unknown_30[0x10];
    s32 duration;
    s32 left;
    u8 unknown_48[0x10];
    f32 distance;
} Trail;

typedef struct Object {
    Vector position;
    u8 unknown_10[0x10];
    Vector direction;
    u8 unknown_30[4];
    Vector *last;
    Vector *center;
} Object;

extern f32 distance_between_xyz_points(void *, void *);
extern void normalize_vector3_in_place(void *);
extern f32 scale_normalize_xyz_copy_and_return_length(void *, void *, f32);
extern void func_001367F0(void *, void *, void *);
extern void emit_render_packet_state(s32);

static inline void set_vector(Vector *vector, f32 x, f32 y, f32 z, f32 w)
{
    vector->x = x;
    vector->y = y;
    vector->z = z;
    vector->w = w;
}

/* Adds one step to a trail that turns its flat side to the viewer. */
void func_002D0EE0(Object *object, Trail *trail, Vector *color)
{
    Vector *last = object->last;
    Style *style = trail->style;
    f32 width;
    f32 ratio;
    f32 part;
    s32 age;
    Vector points[2];
    Vector coordinates[2];
    Vector view;
    Vector side;
    Vector offset;
    Vector shade;

    trail->distance += distance_between_xyz_points(object, last);
    if (!(trail->distance <= style->range)) {
        shade.x = color->x;
        shade.y = color->y;
        shade.z = color->z;
        ratio = (f32)trail->left / (f32)trail->duration;
        width = trail->scale * (style->end_width + ratio * (style->width - style->end_width));
        color->w = trail->scale * (style->end_height + ratio * (style->height - style->end_height));
    } else {
        ratio = (f32)trail->left / (f32)trail->duration;
        shade.x = color->x;
        shade.y = color->y;
        shade.z = color->z;
        part = trail->distance / style->range;
        width = trail->scale * (style->end_width + ratio * (style->width - style->end_width));
        color->w = style->height * (trail->scale * part);
    }
    shade.w = color->w;
    vu_subtract(&view, object, trail->eye);
    vu_cross(&side, &object->direction, &view);
    normalize_vector3_in_place(&side);
    scale_normalize_xyz_copy_and_return_length(&offset, &side, width);
    vu_add(&points[0], object->center, &offset);
    vu_subtract(&points[1], object->center, &offset);
    set_vector(&coordinates[0], 1.0f, 0.0f, 1.0f, 1.0f);
    set_vector(&coordinates[1], 1.0f, 1.0f, 1.0f, 1.0f);
    func_001367F0(&points[0], &shade, &coordinates[0]);
    func_001367F0(&points[1], &shade, &coordinates[1]);
    age = trail->duration - trail->left;
    if (age == 25 || age == 50 || age == 75) {
        emit_render_packet_state(1);
        func_001367F0(&points[0], &shade, &coordinates[0]);
        func_001367F0(&points[1], &shade, &coordinates[1]);
    }
}
