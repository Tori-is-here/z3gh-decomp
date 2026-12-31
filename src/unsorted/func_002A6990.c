#include "m2c_prelude.h"

typedef struct Cell {
    s32 state;
    u8 unknown_04[0x1C];
    f32 width, height;
    u8 unknown_28[8];
    s32 blend;
    u8 unknown_34[0x2C];
    f32 scale_x, scale_y;
    u8 unknown_68[0x48];
    f32 unknown_B0, unknown_B4;
    u8 unknown_B8[0x28];
} Cell;

typedef struct Column {
    s32 unknown_00, unknown_04;
} Column;

typedef struct Grid {
    s32 rows, columns;
    u8 unknown_08[0x40];
    Cell **cells;
    u8 unknown_4C[8];
    Column *column_data;
} Grid;

extern const char D_00426110[];
extern Grid *D_0042847C;
extern void *allocate_pool_block(s32, u32, const char *, s32);
extern void *memset(void *, s32, u32);

void func_002A6990(void)
{
    Grid *grid = D_0042847C;
    s32 rows = grid->rows;
    s32 columns = grid->columns;
    s32 i, j, m, n;

    if (rows == 0 || columns == 0) {
        grid->cells = NULL;
        return;
    }
    {
        grid->cells = allocate_pool_block(rows * sizeof(Cell *), 0, D_00426110, 0x526);
        for (i = 0; i < rows; i++) {
            grid->cells[i] = allocate_pool_block(columns * sizeof(Cell), 0, D_00426110, 0x528);
            memset(grid->cells[i], 0, columns * sizeof(Cell));
            for (j = 0; j < columns; j++)
                grid->cells[i][j].state = -1;
        }
        grid->column_data = allocate_pool_block(columns * sizeof(Column), 0, D_00426110, 0x52F);
        memset(grid->column_data, 0, columns * sizeof(Column));
        for (m = 0; m < rows; m++) {
            for (n = 0; n < columns; n++) {
                Cell *cell = &grid->cells[m][n];

                cell->blend = 0x44;
                cell->scale_x = 1.0f;
                cell->scale_y = 1.0f;
                cell->unknown_B0 = 1.0f;
                cell->unknown_B4 = 1.0f;
                cell->width = 300.0f;
                cell->height = 300.0f;
            }
        }
    }
}
