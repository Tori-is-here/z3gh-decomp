#include "m2c_prelude.h"
#include "vector4.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Color {
    f32 r, g, b, a;
} __attribute__((aligned(16))) Color;

typedef struct Data {
    u8 unknown_0000[0x10EC];
    u8 *textures;
} Data;

extern Data *D_00427A04;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void append_render_packet_record(s32, s32);
extern void append_vu_render_record(void *, void *);
extern void flush_render_packet_batch(void);
extern void func_00137320(s32, s32, const void *, s32, u64, u64);
extern void set_resource_translation_context(u8 *, s32);

static inline void start_flash(s32 *flags, u8 *fog, f32 flash, u32 kind)
{
    if (flash > 0.0f) {
        u8 value;

        *flags |= 0x8000;
        value = 255.0f * flash / 10.0f;
        *fog = 0 > value ? 0 : value;
    } else if (kind) {
        *flags |= 0x8000;
    }
}

/* Draws one gauge of the fight screen in three layers. */
void func_0025ADB0(void *unused, s32 mode, f32 width, f32 ratio, f32 flash)
{
    Data *data = D_00427A04;
    s32 flags = 0x40000934;
    Vector origins[2] = {{103.0f, 392.0f, 0.0f, 1.0f}, {497.0f, 392.0f, 0.0f, 1.0f}};
    s32 i;
    Color colors[2][3] = {
        {{1.0f, 1.0f, 1.0f, 1.0f}, {0.0f, 0.5f, 1.0f, 0.12f}, {0.5f, 1.0f, 1.0f, 0.27f}},
        {{1.0f, 0.5f, 0.5f, 1.0f}, {1.0f, 0.38f, 0.38f, 0.12f}, {1.0f, 0.99f, 0.82f, 0.27f}},
    };
    f32 shift;
    s32 textures[2][3] = {{15, 26, 26}, {16, 26, 26}};
    s32 blends[3] = {0x44, 0x44, 0x48};
    f32 length;
    Vector points[4];
    u8 fog = 0;
    Vector coordinates[4];
    u32 kind = mode & 0x300;
    s32 side = mode & 1;
    f32 rise;

    for (i = 0; i < 4; i++) {
        vu_copy(&points[i], &origins[side]);
        coordinates[i].x = 1.0f;
        coordinates[i].y = 1.0f;
        coordinates[i].z = 1.0f;
        coordinates[i].w = 1.0f;
    }
    g_mode_render_context_reset_word_00427EB8 = 0;
    set_resource_translation_context(data->textures, 0x4000000);
    shift = 184.0f * ratio;
    rise = 24.0f * ratio;
    start_flash(&flags, &fog, flash, kind);
    length = 163.0f * width;
    points[0].x = side & 1 ? points[0].x - length - 21.0f : 21.0f + points[0].x;
    points[0].y = origins[side].y - 22.0f;
    coordinates[0].x = side & 1 ? 184.0f - length : 1.0f;
    coordinates[0].y = 23.0f;
    points[1].x = side & 1 ? points[1].x - length : points[1].x;
    coordinates[1].x = side & 1 ? 184.0f - length : 1.0f;
    coordinates[1].y = 1.0f;
    points[2].x = side & 1 ? points[2].x : points[2].x + length;
    coordinates[2].x = side & 1 ? 184.0f : 1.0f + length;
    coordinates[2].y = 1.0f;
    points[3].x = side & 1 ? points[3].x - 21.0f : 21.0f + (points[3].x + length);
    points[3].y = origins[side].y - 22.0f;
    coordinates[3].x = side & 1 ? 184.0f : 1.0f + length;
    coordinates[3].y = 23.0f;
    for (i = 0; i < 3; i++) {
        func_00137320(2, flags, &colors[side][i], textures[side][i], blends[i], 0);
        if (fog)
            append_render_packet_record(0xFFFFFF, fog);
        else if (kind & 0x100)
            append_render_packet_record(0, 0x3F);
        else if (kind & 0x200)
            append_render_packet_record(0, 0x7F);
        if (i == 1) {
            if (side & 1) {
                coordinates[0].x = length + shift;
                coordinates[1].x = length + shift;
                coordinates[2].x = shift;
                coordinates[3].x = shift;
            } else {
                coordinates[0].x = shift;
                coordinates[1].x = shift;
                coordinates[2].x = length + shift;
                coordinates[3].x = length + shift;
            }
            coordinates[0].x /= 2.0f;
            coordinates[1].x /= 2.0f;
            coordinates[2].x /= 2.0f;
            coordinates[3].x /= 2.0f;
        } else if (i == 2) {
            if (side & 1) {
                coordinates[0].x = shift;
                coordinates[1].x = shift;
                coordinates[2].x = length + shift;
                coordinates[3].x = length + shift;
            } else {
                coordinates[0].x = length + shift;
                coordinates[1].x = length + shift;
                coordinates[2].x = shift;
                coordinates[3].x = shift;
            }
            coordinates[0].x /= 2.0f;
            coordinates[1].x /= 2.0f;
            coordinates[2].x /= 2.0f;
            coordinates[3].x /= 2.0f;
            coordinates[0].y = rise / 2.0f;
            coordinates[3].y = rise / 2.0f;
            coordinates[1].y = (24.0f + rise) / 2.0f;
            coordinates[2].y = (24.0f + rise) / 2.0f;
        }
        append_vu_render_record(&points[0], &coordinates[0]);
        append_vu_render_record(&points[1], &coordinates[1]);
        append_vu_render_record(&points[2], &coordinates[2]);
        append_vu_render_record(&points[3], &coordinates[3]);
        flush_render_packet_batch();
    }
}
