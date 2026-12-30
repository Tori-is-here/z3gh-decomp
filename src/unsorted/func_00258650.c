#include "m2c_prelude.h"
typedef struct Range { f32 left, unknown_04, right, unknown_0C; } Range;
typedef struct Path { s32 character; s8 kind; s8 glyphs[11]; } Path;
typedef struct Paths { s32 unknown_00, count; Path *paths; } Paths;
typedef struct Info { u8 unknown_00[8]; s16 *characters; u8 unknown_0C; s8 count; } Info;
typedef struct Source { Info *info; s32 unknown_04; Paths *paths; } Source;
typedef struct Font { u8 unknown_00[8]; Source *source; s32 unknown_0C; Path *path; } Font;
typedef struct Text { f32 x; u8 unknown_04[0x1C]; f32 spacing; f32 unknown_24; f32 scale; f32 unknown_2C; s32 flags; s16 character, kind; u8 unknown_38[4]; s8 glyph; } Text;
extern f32 func_00258520(Font *, Text *);
extern Range D_0040B5F0[];
static inline f32 absolute(f32 value)
{
    asm {
        abs.s value, value
    }
    return value;
}
static inline f32 scale_width(f32 scale, f32 width)
{
    return scale * width;
}
static inline Path *find_path(Font *font, Text *text)
{
    Paths *paths = font->source->paths;
    Path *found = 0;
    s32 i;
    if (font->path) {
        Info *info = font->source->info;
        for (i = 0; i < info->count; i++) {
            if (text->character == info->characters[i]) {
                found = font->path;
                break;
            }
        }
    }
    if (!found) {
        for (i = 0; i < paths->count; i++) {
            Path *path = &paths->paths[i];
            if (path->character == text->character && path->kind == text->kind) {
                found = path;
                break;
            }
        }
    }
    return found;
}
f32 func_00258650(Font *font, Text *text)
{
    Path *path = find_path(font, text);
    f32 start;
    s32 i;
    if (!path) {
        if (text->glyph == 27)
            return func_00258520(font, text);
        return 0.0f;
    }
    start = text->x;
    if (text->flags & 3) {
        f32 spacing = text->flags & 0x10 ? text->spacing : 0.0f;
        f32 scale = text->flags & 0x20 ? text->scale : 1.0f;
        f32 total = 0.0f;
        for (i = 0; i < 7 && path->glyphs[i] != 27; i++) {
            s32 glyph = path->glyphs[i];
            f32 width = 0.0f;
            if (glyph >= 0 && glyph < 27)
                width = absolute(D_0040B5F0[glyph].right - D_0040B5F0[glyph].left);
            width = scale_width(scale, width);
            if (i != 0 && width)
                width += spacing;
            total += width;
        }
        if (text->flags & 2)
            total *= 0.5f;
        text->x -= total;
        text->flags &= ~3;
    }
    for (i = 0; i < 7 && path->glyphs[i] != 27; i++) {
        text->glyph = path->glyphs[i];
        text->x += func_00258520(font, text);
    }
    return start - text->x;
}
