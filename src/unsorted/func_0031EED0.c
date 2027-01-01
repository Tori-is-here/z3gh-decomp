#include "m2c_prelude.h"

typedef struct Position {
    f32 x, y;
} Position;

typedef struct Size {
    f32 width, height;
} Size;

typedef struct Style {
    Size size;
    f32 spacing, scale;
    u8 r, g, b, a;
    s32 unknown_14;
    u32 flags;
    Position position;
} Style;

typedef struct Glyph {
    s16 bank, number;
    u8 unknown_04[0x1C];
    s32 flags;
} Glyph;

typedef struct Entry {
    Glyph *parts[16];
    u16 hidden, unknown_42, unknown_44, flags;
} Entry;

extern s32 func_002582D0(s32, s32);
extern f32 func_00258060(s32);
extern f32 func_0031ECC0(void *, Glyph *, Style *);

/* The width of all skills of an entry, with the two marks around it. */
static inline f32 entry_width(Entry *entry)
{
    f32 width = 0.0f;
    s32 i;
    if (!entry)
        return width;
    for (i = 0; entry->parts[i]; i++)
        width += func_00258060(func_002582D0(entry->parts[i]->bank, entry->parts[i]->number));
    if (entry->flags & 1)
        width += 2.0f * func_00258060(func_002582D0(1, 0));
    return width;
}

/* Draws the skills of an entry from left to right, aligned the way its style asks for. */
void func_0031EED0(void *font, Entry *entry, Style *source)
{
    if (!font || !entry)
        return;
    {
        Style style;
        u32 *flags = &style.flags;
        Position *position = &style.position;
        s32 i;

        style.size = source->size;
        style.spacing = source->spacing;
        style.scale = source->scale;
        style.r = source->r;
        style.g = source->g;
        style.b = source->b;
        style.a = source->a;
        style.unknown_14 = source->unknown_14;
        *flags = source->flags;
        *position = source->position;
        switch (*(volatile u32 *)&source->flags & 3) {
        case 1:
            style.position.x = source->position.x - entry_width(entry);
            break;
        case 2:
            style.position.x = source->position.x - entry_width(entry) / 2.0f;
            break;
        case 0:
        default:
            style.position.x = source->position.x;
            break;
        }
        style.flags &= ~3;
        for (i = 0; entry->parts[i]; i++) {
            if (!(entry->hidden & (1 << i)))
                style.position.x += func_0031ECC0(font, entry->parts[i], &style);
        }
    }
}
