#include "m2c_prelude.h"

typedef struct {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
} GlyphBounds;

extern const GlyphBounds D_0040B5F0[27];
extern float __s_abs(float);

f32 func_00258060(s32 glyph)
{
    f32 width = 0.0f;

    if (glyph >= 0 && glyph < 27) {
        const GlyphBounds *bounds = &D_0040B5F0[glyph];

        width = __s_abs(bounds->right - bounds->left);
    }
    return width;
}
