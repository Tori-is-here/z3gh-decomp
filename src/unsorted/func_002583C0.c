#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct GlyphRect {
    f32 left, top, right, bottom;
} GlyphRect;

typedef struct GlyphDraw {
    f32 timing;
    u32 flags;
    u8 unknown_08[8];
    u8 *scene;
    s32 context;
    s16 count;
    s16 mode;
    u8 unknown_1C[4];
    f32 origin[4];
    u8 unknown_30[0x10];
    GlyphRect inset;
    f32 direction[4];
} GlyphDraw;

typedef struct Source {
    void *table;
    u8 *scene;
} Source;

typedef struct Font {
    s32 context;
    s32 common_context;
    Source *source;
    Source *common;
} Font;

typedef struct Text {
    f32 origin[4];
    f32 direction[4];
    u8 unknown_20[0x10];
    u32 flags;
    s16 action;
    s16 kind;
    u8 unknown_38[4];
    s8 glyph;
} Text;

extern const GlyphRect D_0040B7B0[];
extern void *memset(void *, s32, u32);
extern void *memcpy(void *, const void *, u32);
extern f32 func_00257E40(GlyphDraw *, Text *, f32, f32);

typedef struct Record {
    u8 kind;
    u8 unknown_01[0x27];
} Record;

extern Record D_0049612A[];

static inline f32 absolute(f32 value)
{
    asm volatile {
        abs.s value, value
    }
    return value;
}

f32 func_002583C0(Font *font, Text *text)
{
    GlyphDraw draw;
    s8 kind = D_0049612A[text->action].kind & 3;
    const GlyphRect *rect = &D_0040B7B0[kind];

    memset(&draw, 0, sizeof(draw));
    vu_copy(draw.origin, text->origin);
    memcpy(&draw.inset, rect, sizeof(draw.inset));
    draw.inset.left += 0.5f;
    draw.inset.top += 0.5f;
    draw.inset.right -= 0.5f;
    draw.inset.bottom -= 0.5f;
    vu_copy(draw.direction, text->direction);
    draw.timing = 0.0f;
    draw.flags = (text->flags & 0x30000) >> 15 | 1;
    draw.scene = font->common->scene;
    draw.context = font->common_context;
    draw.count = 1;
    draw.mode = 0;
    return func_00257E40(&draw, text, absolute(rect->right - rect->left), absolute(rect->bottom - rect->top));
}
