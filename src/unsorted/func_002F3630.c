#include "m2c_prelude.h"
#include <stddef.h>

typedef struct GlyphFont GlyphFont;

typedef union {
    u128 alignment;
    struct {
        f32 x, y, depth, scale;
        f32 modulation[4];
        u8 reserved20[0x10];
        u32 flags;
        u8 reserved34[8];
        s8 glyph;
        u8 reserved3d[3];
    } draw;
} GlyphEmitConfig;

extern u8 *D_00427A04;
extern s32 D_0057E800[];
extern s32 D_0057E860[];
extern f32 D_0057E864[], D_0057E868[];
extern f32 func_00258060(s32 glyph);
extern f32 func_00258520(GlyphFont *font, const GlyphEmitConfig *config);
extern void *memset_00125858(void *, s32, u32);

void func_002F3630(void)
{
    GlyphFont *font;
    GlyphEmitConfig config;
    f32 x;
    f32 width = 0.0f;
    s32 i = 0;
    s32 glyph;
    const s32 *row = D_0057E800;
    u32 flags;
    font = *((GlyphFont **)(D_00427A04 + 0x114C));
    while (i < 16 && (glyph = row[4]) != -1) {
        width += func_00258060(glyph);
        row++;
        i++;
    }

    x = D_0057E864[0];
    if (font == 0) {
        return;
    }
    memset_00125858(&config, 0, sizeof(config));
    flags = D_0057E860[0];
    switch (flags & 3u) {
    case 0:
        break;

    case 1:
        x -= width;
        break;

    case 2:
        width *= 0.5f;
        x -= width;
        break;
    }

    config.draw.flags |= flags & 0xcu;
    config.draw.flags |= 0x10000u;
    config.draw.x = x;
    config.draw.y = D_0057E868[0];
    config.draw.scale = 1.0f;
    config.draw.modulation[0] = 1.0f;
    config.draw.modulation[1] = 1.0f;
    config.draw.modulation[2] = 1.0f;
    config.draw.modulation[3] = 1.0f;
    {
        s32 emitted = 0;
        const s32 *next = D_0057E800;
        s8 *destination = &config.draw.glyph;
        s32 code;
        while (emitted < 16 && (code = next[4]) != -1) {
            *destination = code;
            config.draw.x += func_00258520(font, &config);
            next++;
            emitted++;
        }
    }
}
