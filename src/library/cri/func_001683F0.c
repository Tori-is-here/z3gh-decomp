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

extern Table D_003C9F40;

void *memcpy(void *, const void *, u32);
void func_00167800(char *);

s32 func_001683F0(Entry *arg0, char *arg1, s32 arg2, s32 arg3, s32 arg4)
{
    s32 position = 0;
    s32 start = 0;
    s32 used = 0;

    while (arg1[position] != 0) {
        if (arg1[position] == 10 || arg1[position] == 0) {
            s32 size;
            char *name;
            if (arg1[position + 1] == 10 || arg1[position + 1] == 0)
                position++;
            size = position - start;
            if (arg1[position - 1] == 10 || arg1[position - 1] == 13)
                arg1[position - 1] = 0;
            if (arg1[position - 2] == 10 || arg1[position - 2] == 13)
                arg1[position - 2] = 0;
            name = (char *)&arg0[arg3] + (arg4 + 1) * used;
            memcpy(name, arg1 + start, size);
            func_00167800(name);
            if (name[size - 1] != 0)
                name[size] = 0;
            start = position + 1;
            used++;
            if (used == arg3)
                break;
        }
        position++;
        if (arg2 < position)
            break;
    }
    if (D_003C9F40.entries == NULL) {
        D_003C9F40.stride = arg4;
        D_003C9F40.entries = arg0;
        D_003C9F40.count = arg3;
        D_003C9F40.used = used;
    }
    return used;
}
