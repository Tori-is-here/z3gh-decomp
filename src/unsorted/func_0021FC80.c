#include "m2c_prelude.h"
#include "vector4.h"

typedef struct Color {
    u8 red, green, blue, alpha;
} Color;

typedef struct RenderRecord {
    f32 angle;
    u32 flags;
    s32 blend;
    u32 clip;
    u8 *resource;
    s32 resource_flags;
    s16 resource_id, resource_group;
    Color offset;
    Vector4 position;
    f32 left, top, right, bottom;
    f32 min_u, min_v, max_u, max_v;
    Vector4 color;
} RenderRecord;

typedef struct Style {
    Vector4 color;
    Color offset;
    u8 unknown_14[12];
} Style;

typedef struct Frame {
    RenderRecord *record;
    u8 unknown_04[12];
    Style styles[2];
} Frame;

extern Frame D_00541820;
extern void render_record_if_active(RenderRecord *);

static inline void set_offset(RenderRecord *record, Color *offset)
{
    record->offset.red = offset->red;
    record->offset.green = offset->green;
    record->offset.blue = offset->blue;
    record->offset.alpha = offset->alpha;
}

static inline void set_color(RenderRecord *record, Vector4 *color)
{
    record->color.v[0] = color->v[0];
    record->color.v[1] = color->v[1];
    record->color.v[2] = color->v[2];
    record->color.v[3] = color->v[3];
}

void func_0021FC80(f32 width, f32 height, s32 kind)
{
    f32 right = width / 2.0f;
    f32 bottom = height / 2.0f;
    f32 top;
    f32 left;

    if (kind == 0) {
        set_offset(D_00541820.record, &D_00541820.styles[0].offset);
        set_color(D_00541820.record, &D_00541820.styles[0].color);
    } else {
        set_offset(D_00541820.record, &D_00541820.styles[1].offset);
        set_color(D_00541820.record, &D_00541820.styles[1].color);
    }
    left = -right;
    top = -bottom;
    D_00541820.record->left = left;
    D_00541820.record->top = top;
    D_00541820.record->right = right >= 30.0f ? 32.0f + D_00541820.record->left - 2.0f : 0.0f;
    D_00541820.record->bottom = bottom >= 30.0f ? 32.0f + D_00541820.record->top - 2.0f : 0.0f;
    D_00541820.record->min_u = 1.0f;
    D_00541820.record->min_v = 1.0f;
    D_00541820.record->max_u = 31.0f;
    D_00541820.record->max_v = 31.0f;
    render_record_if_active(D_00541820.record);
    D_00541820.record->top = bottom;
    D_00541820.record->bottom = bottom >= 30.0f ? 2.0f + (D_00541820.record->top - 32.0f) : 0.0f;
    render_record_if_active(D_00541820.record);
    D_00541820.record->left = right;
    D_00541820.record->right = right >= 30.0f ? 2.0f + (D_00541820.record->left - 32.0f) : 0.0f;
    render_record_if_active(D_00541820.record);
    D_00541820.record->top = top;
    D_00541820.record->bottom = bottom >= 30.0f ? 32.0f + D_00541820.record->top - 2.0f : 0.0f;
    render_record_if_active(D_00541820.record);
    if (right > 30.0f) {
        D_00541820.record->left = 32.0f - right - 2.0f;
        D_00541820.record->top = top;
        D_00541820.record->right = 2.0f + (right - 32.0f);
        D_00541820.record->bottom = 32.0f + D_00541820.record->top - 2.0f;
        D_00541820.record->min_u = 30.0f;
        D_00541820.record->min_v = 1.0f;
        D_00541820.record->max_u = 31.0f;
        D_00541820.record->max_v = 31.0f;
        render_record_if_active(D_00541820.record);
        D_00541820.record->top = bottom;
        D_00541820.record->bottom = 2.0f + (D_00541820.record->top - 32.0f);
        render_record_if_active(D_00541820.record);
    }
    if (bottom > 30.0f) {
        D_00541820.record->left = left;
        D_00541820.record->top = 32.0f - bottom - 2.0f;
        D_00541820.record->right = 32.0f + D_00541820.record->left - 2.0f;
        D_00541820.record->bottom = 2.0f + (bottom - 32.0f);
        D_00541820.record->min_u = 1.0f;
        D_00541820.record->min_v = 30.0f;
        D_00541820.record->max_u = 31.0f;
        D_00541820.record->max_v = 31.0f;
        render_record_if_active(D_00541820.record);
        D_00541820.record->left = right;
        D_00541820.record->right = 2.0f + (D_00541820.record->left - 32.0f);
        render_record_if_active(D_00541820.record);
    }
    if (right > 30.0f && bottom > 30.0f) {
        D_00541820.record->left = 32.0f - right - 2.0f;
        D_00541820.record->top = 32.0f - bottom - 2.0f;
        D_00541820.record->right = 2.0f + (right - 32.0f);
        D_00541820.record->bottom = 2.0f + (bottom - 32.0f);
        D_00541820.record->min_u = 30.0f;
        D_00541820.record->min_v = 30.0f;
        D_00541820.record->max_u = 31.0f;
        D_00541820.record->max_v = 31.0f;
        render_record_if_active(D_00541820.record);
    }
}
