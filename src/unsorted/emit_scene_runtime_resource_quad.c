#include "m2c_prelude.h"

typedef struct Vector { f32 x, y, z, w; } Vector;
typedef struct Image { u8 unknown_00[0x10]; s16 width, height; } Image;
extern u32 update_gs_display_mode(u32);
extern void set_resource_translation_context(u8 *, s32);
extern void func_00137930(s32, void *, s32, u64, u64);
extern void emit_transformed_render_vertex(Vector *, Vector *, Vector *);
extern void flush_render_packet_batch(void);
static inline Image *get_image(u8 *base, s32 number)
{
    return (Image *)(base + ((s32 *)(base + *(s32 *)(base + 0x14)))[number]);
}
void emit_scene_runtime_resource_quad(u8 *base, s32 number, s32 flags, Vector *position)
{
    Vector color;
    Vector corner;
    Vector opposite;
    Vector start;
    Vector end;
    Image *image;
    f32 width;
    f32 height;
    u32 mode = update_gs_display_mode(0);
    image = get_image(base, number);
    color.x = 1.0f;
    color.y = 1.0f;
    width = image->width;
    color.z = 1.0f;
    color.w = 1.0f;
    corner.x = position->x - 0.5f * width - 0.5f;
    end.x = width;
    height = image->height;
    start.x = 0.0f;
    start.y = 0.0f;
    end.y = height;
    opposite.x = corner.x + width + 0.5f;
    corner.y = position->y - 0.5f * height - 0.5f;
    opposite.z = position->z;
    corner.z = position->z;
    start.z = 1.0f;
    end.z = 1.0f;
    opposite.y = corner.y + height + 0.5f;
    set_resource_translation_context(base, flags);
    func_00137930(0x40000C26, 0, number, 0x44, ((s64)(image->width - 1) << 14) | 0xA | ((s64)(image->height - 1) << 34));
    emit_transformed_render_vertex(&corner, &color, &start);
    emit_transformed_render_vertex(&opposite, &color, &end);
    corner.y -= 1.0f;
    opposite.y -= 1.0f;
    opposite.z -= 1.0f;
    color.w = 0.25f;
    emit_transformed_render_vertex(&corner, &color, &start);
    emit_transformed_render_vertex(&opposite, &color, &end);
    corner.y += 2.0f;
    opposite.y += 2.0f;
    opposite.z -= 1.0f;
    emit_transformed_render_vertex(&corner, &color, &start);
    emit_transformed_render_vertex(&opposite, &color, &end);
    flush_render_packet_batch();
    update_gs_display_mode(mode);
}
