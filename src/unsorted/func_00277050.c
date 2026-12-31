#include "m2c_prelude.h"
typedef struct Item { u8 unknown_00[0xC]; s16 kind; s16 unknown_0E; s32 flags; } Item;
typedef struct List { u8 unknown_00[0x60]; s32 filter; s32 top; s32 cursor; s32 count; u8 unknown_70[0xC]; Item items[1]; } List;
extern List *D_004283A8;
static inline s32 count_items(void)
{
    s32 total = 0;
    s32 i;

    if (D_004283A8->filter == 0) {
        total = D_004283A8->count;
    } else {
        for (i = 0; i < D_004283A8->count; i++) {
            if (D_004283A8->items[i].kind == D_004283A8->filter - 1)
                total++;
        }
    }
    return total;
}
static inline s32 move_to(s32 position, s32 total)
{
    s32 row = position - D_004283A8->top;

    if (row < 4) {
        if (row < 0) {
            D_004283A8->top = position;
            D_004283A8->cursor = 0;
        } else {
            D_004283A8->cursor = row;
        }
    } else {
        s32 top = position - D_004283A8->cursor;

        if (total - top >= 4) {
            D_004283A8->top = top;
        } else {
            D_004283A8->top = total - 4;
            if (D_004283A8->top < 0)
                D_004283A8->top = 0;
            D_004283A8->cursor = position - D_004283A8->top;
        }
    }
    return 1;
}
static inline s32 find_previous(s32 is_second)
{
    s32 mask = is_second ? 4 : 2;
    s32 found = -1;
    s32 current;
    s32 i;

    if (D_004283A8->filter == 0) {
        for (i = 0; i < D_004283A8->count; i++) {
            if (D_004283A8->items[i].flags & mask) {
                current = D_004283A8->top + D_004283A8->cursor;
                if (i < current)
                    found = i;
                else if (i == current && found >= 0)
                    break;
                else if (i > current && found < i)
                    found = i;
            }
        }
    } else {
        s32 position = 0;
        s32 n;

        for (n = 0; n < D_004283A8->count; n++) {
            Item *item = &D_004283A8->items[n];

            if (item->kind == D_004283A8->filter - 1) {
                if (item->flags & mask) {
                    current = D_004283A8->top + D_004283A8->cursor;
                    if (position < current)
                        found = position;
                    else if (position == current && found >= 0)
                        break;
                    else if (position > current && found < position)
                        found = position;
                }
                position++;
            }
        }
    }
    return found;
}
s32 func_00277050(s32 is_second)
{
    s32 total = count_items();
    s32 found = find_previous(is_second);
    if (found >= 0)
        return move_to(found, total);
    return 0;
}
