#include "m2c_prelude.h"

/* Draws one picture of a texture bank centred on a position, then draws it
 * twice more at a quarter of the opacity, one line higher and one line lower. */

typedef struct Vector {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vector;

/* A 16-bit read without the extra sign extension. */
typedef struct Bits_s16 {
    s16 value : 16;
} Bits_s16;

#define WIDTH(image) (((Bits_s16 *)&(image)->width)->value)

typedef struct Image {
    u8 unknown_00[0x10];
    s16 width;
    s16 height;
} Image;

typedef struct Bank {
    u8 unknown_00[0x14];
    s32 table;
} Bank;

extern void emit_transformed_render_vertex(Vector *, Vector *, Vector *);
extern void flush_render_packet_batch(void);
extern void func_00137930(s32, void *, s32, u64, u64);
extern void set_resource_translation_context(Bank *, s32);
extern u32 update_gs_display_mode(u32);

static inline Image *get_image(Bank *bank, s32 number)
{
    u8 *base = (u8 *)bank;
    s32 *offsets = (s32 *)(base + bank->table);

    return (Image *)(base + offsets[number]);
}

void func_00310A70(Vector *position, Vector *color, Bank *bank, u32 number, s32 flags)
{
    Vector corner;
    Vector opposite;
    Vector start;
    Vector end;
    Image *image;
    u32 mode;
    f32 y;

    mode = update_gs_display_mode(0);
    image = get_image(bank, number);
    corner.x = position->x - WIDTH(image) * 0.5f - 0.5f;
    y = position->y;
    end.x = image->width;
    start.z = 1.0f;
    end.z = 1.0f;
    corner.y = y - image->height * 0.5f - 0.5f;
    opposite.x = corner.x + WIDTH(image) + 0.5f;
    corner.z = position->z;
    opposite.z = position->z;
    opposite.y = corner.y + image->height + 0.5f;
    end.y = image->height;
    start.x = 0.0f;
    start.y = 0.0f;
    set_resource_translation_context(bank, flags);
    func_00137930(0x40001826, 0, number, 0x44,
                  ((s64)(WIDTH(image) - 1) << 14) | 0xA | ((s64)(image->height - 1) << 34));

    emit_transformed_render_vertex(&corner, color, &start);
    emit_transformed_render_vertex(&opposite, color, &end);

    corner.y -= 1.0f;
    opposite.y -= 1.0f;
    opposite.z -= 1.0f;
    color->w = 0.25f;
    emit_transformed_render_vertex(&corner, color, &start);
    emit_transformed_render_vertex(&opposite, color, &end);
    corner.y += 2.0f;
    opposite.y += 2.0f;
    opposite.z -= 1.0f;
    emit_transformed_render_vertex(&corner, color, &start);
    emit_transformed_render_vertex(&opposite, color, &end);
    flush_render_packet_batch();
    update_gs_display_mode(mode);
}
