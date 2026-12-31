#include "m2c_prelude.h"
#include "vector4.h"

typedef struct Point {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Point;

typedef struct Bounds {
    f32 left, top, right, bottom;
} Bounds;

typedef struct Record {
    f32 angle;
    s32 flags, blend;
    u32 clamped;
    u8 *resource;
    s32 palette;
    s16 texture, bank;
    u8 fog_red, fog_green, fog_blue, fog;
    Vector4 position;
    f32 left, top, right, bottom;
    Bounds bounds;
    Vector4 color;
} Record;

extern s32 D_0042805C, D_00428308;
extern f32 D_0042830C, D_00428310;
extern void append_render_packet_record(s32, s32);
extern void append_vu_render_record(void *, f32 *);
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern void flush_render_packet_batch(void);
extern void func_00137320(s32, s32, const f32 *, s32, u64, u64);
extern void func_00137930(s32, const f32 *, s32, u64, u64);
extern void lookup_phase_sine_cosine(u32, f32 *, f32 *);
extern u32 update_gs_display_mode(u32);

static inline void select_resource(u8 *resource, s32 palette, s32 bank)
{
    D_004282F8 = resource;
    D_00428300 = palette;
    D_004282FC = bank;
    set_resource_translation_context(resource, palette);
    g_mode_render_context_reset_word_00427EB8 = bank;
}

static inline u64 get_region(const Bounds *bounds)
{
    s32 min_u, max_u, min_v, max_v;

    if (bounds->left < bounds->right) {
        min_u = bounds->left;
        max_u = bounds->right - 1.0f;
    } else {
        min_u = bounds->right;
        max_u = bounds->left - 1.0f;
    }
    if (bounds->top < bounds->bottom) {
        min_v = bounds->top;
        max_v = bounds->bottom - 1.0f;
    } else {
        min_v = bounds->bottom;
        max_v = bounds->top - 1.0f;
    }
    return 0xA | (s64)min_u << 4 | (s64)max_u << 14 | (s64)min_v << 24 | (s64)max_v << 34;
}

static inline void move_points(Record *record, Point *points)
{
    if (record->flags & 8) {
        points[0].x += D_0042830C;
        points[1].x += D_0042830C;
    }
    if (record->flags & 0x10) {
        points[0].y += D_00428310;
        points[1].y += D_00428310;
    }
}

void render_record_nonnegative_mode(Record *record)
{
    s32 flags;
    s32 fogged;
    s32 fog_color;
    u64 region;
    u64 blend;
    Bounds bounds;
    Point points[2];
    Point coordinates[2];
    Point straight[2];
    Point straight_coordinates[2];

    bounds = record->bounds;
    if (record->resource != NULL) {
        select_resource(record->resource, record->palette, record->bank);
    } else {
        record->resource = D_004282F8;
        record->bank = D_004282FC;
    }
    flags = 0x40000124;
    if (record->blend != 0) {
        flags |= 0x800;
        switch (record->blend) {
        case 1:
            blend = 0x44;
            break;
        case 2:
            blend = 0x48;
            break;
        case 3:
            blend = 0x42;
            break;
        }
    } else {
        flags |= 0x1000;
        blend = 0;
    }
    if (record->fog > 0) {
        fogged = 1;
        flags |= 0x8000;
    } else {
        fogged = 0;
    }
    if (record->clamped == 0)
        region = record->clamped;
    else
        region = get_region(&record->bounds);
    if (D_00428308 != 0)
        update_gs_display_mode((record->flags & 6) | (D_0042805C & 1));
    fog_color = record->fog_red | record->fog_green << 8 | record->fog_blue << 16;
    if (record->angle) {
        f32 sine, cosine;
        f32 c;
        f32 x;
        f32 y;

        func_00137320(1, flags, record->color.v, record->texture, blend, region);
        if (fogged)
            append_render_packet_record(fog_color, record->fog);
        lookup_phase_sine_cosine((s16)(s32)(32768.0f * record->angle / 180.0f), &sine, &cosine);
        x = record->left;
        c = cosine;
        y = record->top;
        points[0].x = record->position.v[0] + x * c - y * sine;
        points[0].y = record->position.v[1] + x * sine + y * c;
        points[0].z = record->position.v[2];
        points[0].w = 1.0f;
        coordinates[0].x = bounds.left;
        coordinates[0].y = bounds.top;
        coordinates[0].z = 1.0f;
        x = record->right;
        points[1].x = record->position.v[0] + x * c - y * sine;
        points[1].y = record->position.v[1] + x * sine + y * c;
        points[1].z = record->position.v[2];
        points[1].w = 1.0f;
        coordinates[1].x = bounds.right;
        coordinates[1].y = bounds.top;
        coordinates[1].z = 1.0f;
        move_points(record, points);
        append_vu_render_record(&points[0], &coordinates[0].x);
        append_vu_render_record(&points[1], &coordinates[1].x);
        x = record->left;
        c = cosine;
        y = record->bottom;
        points[0].x = record->position.v[0] + x * c - y * sine;
        points[0].y = record->position.v[1] + x * sine + y * c;
        coordinates[0].y = bounds.bottom;
        x = record->right;
        points[1].x = record->position.v[0] + x * c - y * sine;
        points[1].y = record->position.v[1] + x * sine + y * c;
        coordinates[1].y = bounds.bottom;
        move_points(record, points);
        append_vu_render_record(&points[0], &coordinates[0].x);
        append_vu_render_record(&points[1], &coordinates[1].x);
    } else {
        func_00137930(flags, record->color.v, record->texture, blend, region);
        if (fogged)
            append_render_packet_record(fog_color, record->fog);
        straight[0].x = record->position.v[0] + record->left;
        straight[0].y = record->position.v[1] + record->top;
        straight[0].z = record->position.v[2];
        straight[0].w = 1.0f;
        straight_coordinates[0].x = bounds.left;
        straight_coordinates[0].y = bounds.top;
        straight_coordinates[0].z = 1.0f;
        straight[1].x = record->position.v[0] + record->right;
        straight[1].y = record->position.v[1] + record->bottom;
        straight[1].z = record->position.v[2];
        straight[1].w = 1.0f;
        straight_coordinates[1].x = bounds.right;
        straight_coordinates[1].y = bounds.bottom;
        straight_coordinates[1].z = 1.0f;
        move_points(record, straight);
        append_vu_render_record(&straight[0], &straight_coordinates[0].x);
        append_vu_render_record(&straight[1], &straight_coordinates[1].x);
    }
    flush_render_packet_batch();
}
