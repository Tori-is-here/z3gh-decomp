#include "m2c_prelude.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Column {
    f32 left, right;
    f32 value;
    f32 slant;
    s32 is_low;
} Column;

extern f32 D_00428280, D_00428284;
extern s32 D_00428308;
extern void append_render_packet_record(s32, u8);
extern void append_vu_render_record(Vector *, Vector *);
extern void flush_render_packet_batch(void);
extern void func_00137320(s32, s32, Vector *, s32, u64, u64);
extern u32 update_gs_display_mode(u32);

#define MIN(a, b) ((a) < (b) ? (a) : (b))

static inline void get(f32 *x, f32 *y)
{
    if (x)
        *x = D_00428280;
    if (y)
        *y = D_00428284;
}

static inline void set_vector(Vector *vector, f32 x, f32 y, f32 z)
{
    vector->x = x;
    vector->y = y;
    vector->z = z;
    vector->w = 1.0f;
}

static inline f32 add(f32 a, f32 b)
{
    return a + b;
}

static inline f32 sub(f32 a, f32 b)
{
    return a - b;
}

static inline f32 raise(f32 a, f32 b)
{
    return b + a;
}

static inline void set_pair(Vector *vector, f32 x, f32 y)
{
    set_vector(vector, x, y, 1.0f);
}

/* Draws one slanted column of a gauge in one of five styles. */
void func_0023FA80(s32 style, Column *column, Vector *color, f32 time)
{
    f32 x, y;
    Vector top_left, top_right, bottom_left, bottom_right;
    Vector from_top_left, from_bottom_left, from_top_right, from_bottom_right;
    f32 height;
    f32 shift;
    f32 full;
    s32 alpha;
    f32 rate = column->value / 1000.0f;

    if (rate <= 0.0f)
        return;
    if (rate > 1.0f)
        rate = 1.0f;
    get(&x, &y);
    if (D_00428308 == 1)
        update_gs_display_mode(3);
    switch (style) {
    case 0:
        if (column->is_low)
            height = 14.0f;
        else
            height = 21.0f;
        set_vector(&bottom_left, column->left + x, 76.0f + y, 0.0f);
        set_vector(&bottom_right, column->right + x, 76.0f + y, 0.0f);
        set_vector(&top_left, x + (column->left + column->slant), 76.0f - height + y, 0.0f);
        set_vector(&top_right, x + (column->right + column->slant), 76.0f - height + y, 0.0f);
        set_vector(&from_top_left, 0.0f, 0.0f, 1.0f);
        set_vector(&from_top_right, 9.0f, 0.0f, 1.0f);
        set_vector(&from_bottom_left, 0.0f, height, 1.0f);
        set_vector(&from_bottom_right, 9.0f, height, 1.0f);
        func_00137320(2, 0x60000934, color, 6, 0x44, 0);
        append_vu_render_record(&bottom_left, &from_bottom_left);
        append_vu_render_record(&bottom_right, &from_bottom_right);
        append_vu_render_record(&top_right, &from_top_right);
        append_vu_render_record(&top_left, &from_top_left);
        flush_render_packet_batch();
        break;
    case 1:
        if (column->is_low)
            height = 13.0f;
        else
            height = 20.0f;
        set_vector(&bottom_left, column->left + x, 75.5f + y, 0.0f);
        set_vector(&bottom_right, column->right + x, 75.5f + y, 0.0f);
        set_vector(&top_left, x + (column->left + column->slant * rate), y + (75.5f - height * rate), 0.0f);
        set_vector(&top_right, x + (column->right + column->slant * rate), y + (75.5f - height * rate), 0.0f);
        top_left.x = add(top_left.x, 1.0f);
        bottom_left.x = add(bottom_left.x, 1.0f);
        top_right.x = sub(top_right.x, 1.0f);
        bottom_right.x = sub(bottom_right.x, 1.0f);
        set_vector(&from_top_left, 0.0f, 0.0f, 1.0f);
        set_vector(&from_top_right, 9.0f, 0.0f, 1.0f);
        set_vector(&from_bottom_left, 0.0f, height * rate, 1.0f);
        set_vector(&from_bottom_right, 9.0f, height * rate, 1.0f);
        func_00137320(2, 0x60000934, color, 8, 0x44, 0);
        append_vu_render_record(&bottom_left, &from_bottom_left);
        append_vu_render_record(&bottom_right, &from_bottom_right);
        append_vu_render_record(&top_right, &from_top_right);
        append_vu_render_record(&top_left, &from_top_left);
        flush_render_packet_batch();
        break;
    case 2:
        if (column->is_low)
            height = 13.0f;
        else
            height = 20.0f;
        set_vector(&bottom_left, column->left + x, 75.5f + y, 0.0f);
        set_vector(&bottom_right, column->right + x, 75.5f + y, 0.0f);
        set_vector(&top_left, x + (column->left + column->slant * rate), y + (75.5f - height * rate), 0.0f);
        set_vector(&top_right, x + (column->right + column->slant * rate), y + (75.5f - height * rate), 0.0f);
        top_left.x = add(top_left.x, 1.0f);
        bottom_left.x = add(bottom_left.x, 1.0f);
        top_right.x = sub(top_right.x, 1.0f);
        bottom_right.x = sub(bottom_right.x, 1.0f);
        set_vector(&from_top_left, 0.0f, 0.0f, 1.0f);
        set_vector(&from_top_right, 9.0f, 0.0f, 1.0f);
        set_vector(&from_bottom_left, 0.0f, height * rate, 1.0f);
        set_vector(&from_bottom_right, 9.0f, height * rate, 1.0f);
        func_00137320(2, 0x60008934, color, 6, 0x44, 0);
        append_render_packet_record(0xFF, 0xFF);
        append_vu_render_record(&bottom_left, &from_bottom_left);
        append_vu_render_record(&bottom_right, &from_bottom_right);
        append_vu_render_record(&top_right, &from_top_right);
        append_vu_render_record(&top_left, &from_top_left);
        flush_render_packet_batch();
        break;
    case 3:
        if (column->is_low)
            height = 13.0f;
        else
            height = 20.0f;
        set_vector(&bottom_left, column->left + x, 75.5f + y, 0.0f);
        set_vector(&bottom_right, column->right + x, 75.5f + y, 0.0f);
        set_vector(&top_left, x + (column->left + column->slant * rate), y + (75.5f - height * rate), 0.0f);
        set_vector(&top_right, x + (column->right + column->slant * rate), y + (75.5f - height * rate), 0.0f);
        top_left.x = add(top_left.x, 1.0f);
        top_right.x = sub(top_right.x, 1.0f);
        bottom_left.x = add(bottom_left.x, 1.0f);
        bottom_right.x = sub(bottom_right.x, 1.0f);
        shift = ((f32)((s32)time % 120) / 120.0f) * 64.0f;
        full = 64.0f - shift;
        set_pair(&from_top_left, full + 8.0f, shift);
        set_pair(&from_top_right, full, shift);
        rate = 64.0f * (f32)rate;
        set_pair(&from_bottom_left, full + 8.0f, raise(shift, rate));
        set_pair(&from_bottom_right, full, raise(shift, rate));
        color->x = 1.0f;
        color->y = 0.8f;
        color->z = 0.0f;
        color->w = 1.0f;
        func_00137320(2, 0x60000934, color, 0x21, 0x48, 0);
        append_vu_render_record(&bottom_left, &from_bottom_left);
        append_vu_render_record(&bottom_right, &from_bottom_right);
        append_vu_render_record(&top_right, &from_top_right);
        append_vu_render_record(&top_left, &from_top_left);
        flush_render_packet_batch();
        shift = 64.0f * ((f32)((s32)time % 120) / 120.0f);
        full = 64.0f - shift;
        set_vector(&from_top_left, full, 0.0f, 1.0f);
        set_vector(&from_top_right, 8.0f + full, 0.0f, 1.0f);
        set_vector(&from_bottom_left, full, rate, 1.0f);
        set_vector(&from_bottom_right, 8.0f + full, rate, 1.0f);
        color->x = 1.0f;
        color->y = 1.0f;
        color->z = 1.0f;
        color->w = 0.39f;
        func_00137320(2, 0x60000934, color, 0x21, 0x44, 0);
        append_vu_render_record(&bottom_left, &from_bottom_left);
        append_vu_render_record(&bottom_right, &from_bottom_right);
        append_vu_render_record(&top_right, &from_top_right);
        append_vu_render_record(&top_left, &from_top_left);
        flush_render_packet_batch();
        break;
    case 4:
        if (column->is_low)
            height = 13.0f;
        else
            height = 20.0f;
        set_vector(&bottom_left, column->left + x, 75.5f + y, 0.0f);
        set_vector(&bottom_right, column->right + x, 75.5f + y, 0.0f);
        set_vector(&top_left, x + (column->left + column->slant * rate), y + (75.5f - height * rate), 0.0f);
        set_vector(&top_right, x + (column->right + column->slant * rate), y + (75.5f - height * rate), 0.0f);
        top_left.x = add(top_left.x, 1.0f);
        bottom_left.x = add(bottom_left.x, 1.0f);
        top_right.x = sub(top_right.x, 1.0f);
        bottom_right.x = sub(bottom_right.x, 1.0f);
        set_vector(&from_top_left, 0.0f, 0.0f, 1.0f);
        set_vector(&from_top_right, 9.0f, 0.0f, 1.0f);
        set_vector(&from_bottom_left, 0.0f, height * rate, 1.0f);
        set_vector(&from_bottom_right, 9.0f, height * rate, 1.0f);
        alpha = 255.0f * color->z;
        alpha = 0 > MIN(alpha, 255) ? 0 : MIN(alpha, 255);
        func_00137320(2, 0x60008934, color, 8, 0x44, 0);
        append_render_packet_record(0xFFFFFF, 255 - alpha);
        append_vu_render_record(&bottom_left, &from_bottom_left);
        append_vu_render_record(&bottom_right, &from_bottom_right);
        append_vu_render_record(&top_right, &from_top_right);
        append_vu_render_record(&top_left, &from_top_left);
        flush_render_packet_batch();
        break;
    }
}
