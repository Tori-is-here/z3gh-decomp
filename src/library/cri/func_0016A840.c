#include "common.h"

typedef struct Entry {
    s32 offset;
    s32 size;
} Entry;

typedef struct Limits {
    u8 pad_00[8];
    s32 count;
    s32 length;
} Limits;

extern Limits D_003CA500;

s32 func_0016A150(const char *, const char *);

void func_0016A840(Entry *arg0, const char *arg1, Entry *arg2, s32 arg3)
{
    s32 i;
    s32 offset;
    s32 start;

    for (i = 0; i < arg3; i++) {
        offset = D_003CA500.length * i + i;
        start = D_003CA500.count * 8;
        if (func_0016A150(arg1, (const char *)arg2 + (start + offset)) == 0) {
            arg0->offset = arg2[i].offset;
            arg0->size = arg2[i].size;
            return;
        }
    }
    arg0->offset = 0;
    arg0->size = 0;
}
