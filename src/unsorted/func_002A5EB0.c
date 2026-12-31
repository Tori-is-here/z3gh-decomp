#include "m2c_prelude.h"

/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/char_disp.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: rewritten to match the Greatest Hits release. */
#include "m2c_prelude.h"

typedef struct Part {
    f32 center_x, center_y, depth, unknown_0C;
    f32 x, y, z, unknown_1C;
    f32 scale_x, scale_y, unknown_28, unknown_2C;
    f32 red, green, blue, alpha;
    f32 left, top, right, bottom;
} Part;

typedef struct Sprite {
    void *texture;
    u8 unknown_04[0xC];
    f32 width;
    f32 height;
    u8 unknown_18[8];
    s32 palette;
    u8 unknown_24[0xC];
    Part part;
} Sprite;

typedef struct Color {
    f32 r, g, b, a;
} Color;

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

extern void func_00137930(s32, void *, void *, s64, s32);
extern void append_vu_render_record(void *, void *);
extern void flush_render_packet_batch(void);

/* Draws one flat picture with its own middle, scale, color and texture area. */
void func_002A5EB0(Sprite *sprite)
{
    Color colors[2];
    Vector points[2];
    Vector coordinates[2];
    Part *part = &sprite->part;
    Vector *end_coordinate;
    Vector *end = &points[1];
    s32 flags;

    points[0].x = part->x - part->center_x * part->scale_x;
    end->x = part->x + part->scale_x * (sprite->width - part->center_x);
    points[0].y = part->y - part->center_y * part->scale_y;
    points[1].y = part->y + part->scale_y * (sprite->height - part->center_y);
    points[0].z = part->depth + part->z;
    points[1].z = part->depth + part->z;
    points[0].w = 1.0f;
    points[1].w = 1.0f;
    colors[0].r = part->red;
    colors[0].g = part->green;
    colors[0].b = part->blue;
    colors[0].a = part->alpha;
    colors[1].r = part->red;
    colors[1].g = part->green;
    colors[1].b = part->blue;
    colors[1].a = part->alpha;
    if (part->alpha > 0.0f) {
        coordinates[0].x = part->left;
        coordinates[0].y = part->top;
        coordinates[0].z = 1.0f;
        coordinates[0].w = 1.0f;
        end_coordinate = &coordinates[1];
        end_coordinate->x = part->right - 0.5f;
        coordinates[1].y = part->bottom - 0.5f;
        coordinates[1].z = 1.0f;
        coordinates[1].w = 1.0f;
        if (sprite->palette != 0) {
            flags = 0x60000924;
        } else {
            flags = 0x40001924;
            func_00137930(flags, colors, sprite->texture, 0, 5);
        }
        func_00137930(flags, colors, sprite->texture, sprite->palette, 5);
        append_vu_render_record(&points[0], &coordinates[0]);
        append_vu_render_record(end, end_coordinate);
        flush_render_packet_batch();
    }
}
