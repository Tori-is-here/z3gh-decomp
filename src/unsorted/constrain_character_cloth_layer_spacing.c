#include "m2c_prelude.h"
#include <stddef.h>
#include "vu_inline.h"

typedef union {
    u128 align;
    f32 lane[4];
} ClothVector;

typedef struct {
    ClothVector position;
    u8 pad10[0x5C];
    f32 separation;
    u8 pad70[0x10];
} ClothSpacingVertex;

typedef struct {
    u8 pad00[0x54];
    ClothSpacingVertex *vertices;
    u8 pad58[0x14];
    s16 width;
    s16 layers;
} ClothSpacingGrid;

extern ClothSpacingGrid *D_0042817C;
extern f32 normalize_vector3_in_place(f32 *);
extern void scale_vector4(f32, f32 *, const f32 *);

typedef char SpacingLayout[(sizeof(ClothSpacingVertex)==0x80 &&
    offsetof(ClothSpacingVertex,separation)==0x6C &&
    offsetof(ClothSpacingGrid,width)==0x6C) ? 1 : -1];

void constrain_character_cloth_layer_spacing(void)
{
    ClothVector delta;
    ClothSpacingGrid *grid = D_0042817C;
    ClothSpacingVertex *current;
    ClothSpacingVertex *prior;
    s32 i;
    s32 layer;
    for (i = 0; i < grid->width; ++i) {
        current = &grid->vertices[i];
        for (layer = 1; layer < grid->layers; ++layer) {
            f32 length;
            f32 spacing;
            prior = current;
            current = &grid->vertices[i + grid->width * layer];
            vu_subtract(&delta, current, prior);
            length = normalize_vector3_in_place(delta.lane);
            spacing = current->separation;
            if (!(length <= spacing)) {
                scale_vector4(spacing, delta.lane, delta.lane);
                vu_add(current, prior, &delta);
            }
        }
    }
}
