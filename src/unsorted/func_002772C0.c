#include "m2c_prelude.h"

typedef struct Row {
    u8 unknown_00[12];
    s16 category;
    s16 unknown_0E;
    s32 flags;
} Row;

typedef struct Menu {
    u8 unknown_00[0x60];
    s32 category;
    s32 top;
    s32 cursor;
    s32 count;
    u8 unknown_70[12];
    Row rows[1];
} Menu;

extern Menu *D_004283A8;

static inline s32 count_rows(void)
{
    s32 i;
    s32 count = 0;
    if (D_004283A8->category == 0)
        count = D_004283A8->count;
    else
        for (i = 0; i < D_004283A8->count; i++)
            if (D_004283A8->rows[i].category == D_004283A8->category - 1)
                count++;
    return count;
}

static inline s32 find_row(s32 mask)
{
    s32 i;
    s32 result = -1;
    if (D_004283A8->category == 0) {
        for (i = 0; i < D_004283A8->count; i++) {
            if (D_004283A8->rows[i].flags & mask) {
                s32 position = D_004283A8->top + D_004283A8->cursor;
                if (i < position && result < 0)
                    result = i;
                else if (i > position) {
                    result = i;
                    break;
                }
            }
        }
    } else {
        s32 index = 0;
        s32 i;
        for (i = 0; i < D_004283A8->count; i++) {
            Row *row = &D_004283A8->rows[i];
            if (row->category == D_004283A8->category - 1) {
                if (row->flags & mask) {
                    s32 position = D_004283A8->top + D_004283A8->cursor;
                    if (index < position && result < 0)
                        result = index;
                    else if (index > position) {
                        result = index;
                        break;
                    }
                }
                index++;
            }
        }
    }
    return result;
}

static inline void set_cursor(s32 found, s32 count)
{
    s32 offset = found - D_004283A8->top;
    if (offset < 4) {
        if (offset >= 0)
            D_004283A8->cursor = offset;
        else {
            D_004283A8->top = found;
            D_004283A8->cursor = 0;
        }
    } else {
        s32 top = found - D_004283A8->cursor;
        if (count - top >= 4) {
            D_004283A8->top = top;
            return;
        }
        D_004283A8->top = count - 4;
        if (D_004283A8->top < 0)
            D_004283A8->top = 0;
        D_004283A8->cursor = found - D_004283A8->top;
    }
}

/* Moves the cursor of a list to the previous or next marked row, and scrolls if needed. */
s32 func_002772C0(s32 second)
{
    s32 count = count_rows();
    s32 found = find_row(second ? 4 : 2);
    if (found >= 0) {
        set_cursor(found, count);
        return 1;
    }
    return 0;
}
