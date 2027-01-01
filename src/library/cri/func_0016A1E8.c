#include "common.h"

typedef struct Entry {
    s32 words[2];
} Entry;

typedef struct Table {
    void *entries;
    s32 used;
    s32 count;
    s32 stride;
} Table;

extern Table D_003CA500;

void *memcpy(void *, const void *, u32);

s32 func_0016A1E8(Entry *arg0, char *arg1, s32 arg2, s32 arg3)
{
    s32 position = 0;
    s32 start = 0;
    s32 used = 0;

    while (arg1[position] != 0) {
        if (arg1[position] == 0x5C)
            arg1[position] = 0x2F;
        if (arg1[position] == 10 || arg1[position] == 13 || arg1[position] == 0) {
            s32 size;
            char *name;
            if (arg1[position + 1] == 10 || arg1[position + 1] == 13 || arg1[position + 1] == 0)
                position++;
            size = position - start;
            if (arg1[position - 1] == 10 || arg1[position - 1] == 13)
                arg1[position - 1] = 0;
            name = &((char *)arg0)[arg2 * 8 + (arg3 + 1) * used];
            memcpy(name, arg1 + start, size);
            if (name[size - 1] != 0)
                name[size] = 0;
            used++;
            start = position + 1;
            if (used == arg2)
                break;
        }
        position++;
    }
    if (D_003CA500.entries == NULL) {
        D_003CA500.stride = arg3;
        D_003CA500.entries = arg0;
        D_003CA500.count = arg2;
        D_003CA500.used = used;
    }
    return used;
}
