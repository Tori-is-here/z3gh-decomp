#include "m2c_prelude.h"

typedef struct Texture { u8 unknown_00[0x10]; s16 width, height; } Texture;
typedef struct Sheet { u8 unknown_00[0x14]; s32 offsets; s32 first; } Sheet;
typedef struct Area { f32 x, y; u8 unknown_08[0x38]; f32 left, top, width, height; } Area;
typedef struct Cell { s32 texture; u8 unknown_04[0x3C]; Area areas[2]; } Cell;
typedef struct Source { Sheet *sheet; s32 unknown_04; } Source;
typedef struct Layout { s32 rows; s32 columns; u8 unknown_08[0x40]; Cell **cells; u8 unknown_4C[8]; Source *sources; } Layout;
extern Layout *D_0042847C;
void func_002A78C0(void)
{
    Layout *layout = D_0042847C;
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < layout->rows; i++) {
        for (j = 0; j < layout->columns; j++) {
            Cell *cell = &layout->cells[i][j];
            Sheet *sheet = layout->sources[j].sheet;

            if (sheet) {
                Texture *texture = (Texture *)((u8 *)sheet + ((s32 *)(sheet->offsets + (s32)sheet))[cell->texture - sheet->first]);

                for (k = 0; k < 2; k++) {
                    Area *area = &cell->areas[k];

                    if (area->x < 0.0f) {
                        area->width = texture->width;
                        area->height = texture->height;
                        area->x = (area->left + area->width) / 2.0f;
                    }
                    if (area->y < 0.0f) {
                        area->width = texture->width;
                        area->height = texture->height;
                        area->y = (area->top + area->height) / 2.0f;
                    }
                }
            }
        }
    }
}
