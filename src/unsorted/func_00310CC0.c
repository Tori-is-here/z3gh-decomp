#include "m2c_prelude.h"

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

extern void append_vu_render_record(Vector *, Vector *);
extern void func_00137930(s32, void *, s32, u64, u64);
extern void set_resource_translation_context(Bank *, s32);
extern u32 update_gs_display_mode(u32);

/* Draws one picture of a texture bank centred on a position. */
void func_00310CC0(Vector *position, Bank *bank, s32 number, s32 flags)
{
    Vector corner;
    Vector opposite;
    Vector start;
    Vector end;
    Image *image;
    u32 mode;

    image = image; /* Needed for the match: it keeps image in the right register. */
    mode = update_gs_display_mode(0);
    image = (Image *)((u8 *)bank + *(s32 *)((u8 *)bank + bank->table + number * 4));
    corner.x = position->x - WIDTH(image) * 0.5f - 0.5f;
    corner.y = position->y - 0.5f * image->height - 0.5f;
    opposite.x = 0.5f + (corner.x + WIDTH(image));
    start.x = 0.0f;
    corner.z = position->z;
    end.y = image->height;
    opposite.z = position->z;
    start.z = 1.0f;
    end.x = image->width;
    opposite.y = corner.y + image->height + 0.5f;
    end.z = 1.0f;
    start.y = 0.0f;
    set_resource_translation_context(bank, flags);
    func_00137930(0x40000C26, 0, number, 0x44,
                  ((s64)(image->width - 1) << 14) | 0xA | ((s64)(image->height - 1) << 34));
    append_vu_render_record(&corner, &start);
    append_vu_render_record(&opposite, &end);
    update_gs_display_mode(mode);
}
