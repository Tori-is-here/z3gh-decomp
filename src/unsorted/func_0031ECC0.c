#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Style { f32 color[4]; u8 r, g, b, a; s32 unknown_14; s32 flags; f32 x, y; } Style;
typedef struct Text { f32 position[4]; f32 color[4]; u8 unknown_20[0x10]; s32 align; s32 unknown_34; u8 r, g, b, a; u8 number; u8 unknown_3D[3]; } Text;
typedef struct Glyph { s16 bank, number; u8 unknown_04[0x1C]; s32 flags; } Glyph;
extern void *memset(void *, s32, u32);
extern s32 func_002582D0(s32, s32);
extern f32 func_00258520(void *, Text *);
f32 func_0031ECC0(void *font, Glyph *glyph, Style *style)
{
    Text text;
    f32 width = 0.0f;

    memset(&text, 0, sizeof(text));
    text.position[0] = style->x;
    text.position[1] = style->y;
    text.position[2] = 0.0f;
    text.position[3] = 1.0f;
    switch (style->flags & 3) {
    case 1:
        text.align |= 1;
        break;
    case 2:
        text.align |= 2;
        break;
    case 0:
        break;
    }
    text.position[1] = style->y;
    switch (style->flags & 0xC) {
    case 4:
        text.align |= 4;
        break;
    case 8:
        text.align |= 8;
        break;
    case 0:
        break;
    }
    text.position[3] = 1.0f;
    vu_copy(text.color, style->color);
    if (style->flags & 0x40) {
        text.r = style->r;
        text.g = style->g;
        text.b = style->b;
        text.a = style->a;
    } else {
        s32 flags = glyph->flags;
        if ((flags & 0x14) == 0x14)
            flags = (flags & ~0x14) | 0x200;
        if (flags & 0x80) {
            text.r = 0x3F;
            text.g = 0x3F;
            text.b = 0xFF;
            text.a = 0x3F;
        } else if (flags & 0x400) {
            text.r = 0xFF;
            text.g = 0x3F;
            text.b = 0x3F;
            text.a = 0x3F;
        } else if (flags & 0x100) {
            text.r = 0x3F;
            text.g = 0xFF;
            text.b = 0x3F;
            text.a = 0x3F;
        } else {
            text.a = 0;
        }
    }
    text.number = func_002582D0(glyph->bank, glyph->number);
    width += func_00258520(font, &text);
    return width;
}
