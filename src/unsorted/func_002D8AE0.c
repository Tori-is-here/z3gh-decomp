#include "m2c_prelude.h"

typedef struct Entry { s32 unknown_00; s32 unknown_04; s32 offset; s32 unknown_0C; } Entry;
typedef struct Row { Entry entries[8]; } Row;
typedef struct Header { u8 kind; u8 unknown_01[3]; s32 count; Row *rows; } Header;
void func_002D8AE0(Header *header)
{
    Row *row;
    s32 i, j;
    header->rows = row = (Row *)((s32)header->rows + (s32)header);
    for (i = 0; i < header->count; i++, row++) {
        for (j = 0; j < 6; j++) {
            if (row->entries[j].offset != 0)
                row->entries[j].offset += (s32)header;
        }
    }
    header->kind = 0x21;
}
