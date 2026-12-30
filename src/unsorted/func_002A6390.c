#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct {s32 first,second;u8 pad8[0x24];} Cell;
typedef union {u128 align;f32 v[4];} Vec;
typedef struct {Vec position;u32 w10,w14,w18,w1C,w20;u8 pad24[0xC];} Row;
typedef struct {s32 count;u8 pad4[8];s32 rows;u8 pad10[0x40];Cell **entries;u8 pad54[8];Row *row_handles;} Pool;
extern Pool *D_0042847C;
extern const char D_00426110[];
extern u8 *allocate_pool_block(s32,u32,const char *,s32);
extern void *memset_00125858(void *,s32,u32);
void func_002A6390(void)
{
    Pool *pool = D_0042847C;
    s32 count = pool->count;
    s32 rows = pool->rows;
    s32 i;
    s32 j;
    if ((count != 0) && (rows != 0))
    {
        pool->entries = (Cell **) allocate_pool_block(count * (sizeof(Cell *)), 0, D_00426110, 0x586);
        for (i = 0; i < count; i++)
        {
            pool->entries[i] = (Cell *) allocate_pool_block(rows * (sizeof(Cell)), 0, D_00426110, 0x588);
            memset_00125858(pool->entries[i], 0, rows * (sizeof(Cell)));
            for (j = 0; j < rows; j++)
            {
                pool->entries[i][j].first = -1;
                pool->entries[i][j].second = -1;
            }

        }

        pool->row_handles = (Row *) allocate_pool_block(rows * (sizeof(Row)), 0, D_00426110, 0x590);
        memset_00125858(pool->row_handles, 0, rows * (sizeof(Row)));
        for (i = 0; i < rows; i++)
        {
            vu_clear(&pool->row_handles[i].position);
            pool->row_handles[i].w14 = 0;
            pool->row_handles[i].w10 = 0;
            pool->row_handles[i].w18 = 0;
            pool->row_handles[i].w1C = 0;
            pool->row_handles[i].w20 = 0;
        }

    }
    else
    {
        pool->entries = 0;
        return;
    }
}
