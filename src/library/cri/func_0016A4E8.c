#include "common.h"

extern const char D_0041B1B8[];
extern const char D_0041B1E0[];
extern const char D_0041B200[];
extern const char D_0041B218[];

void format_deci2_debug_output(const char *, ...);
void func_001661B8(s32);

typedef struct Entry {
    s32 handle;
    s32 size;
} Entry;

typedef struct Table {
    void *entries;
    s32 used;
    s32 count;
    s32 stride;
} Table;

extern Table D_003CA500;
extern s32 D_003CA510;
extern s32 D_003CA514;

void *memset(void *, s32, u32);
void func_00169FC8(const char *, char *);
s32 func_001664C8(const char *, s32);
s64 func_00169670(s32);
s32 func_00166530(s32);

s32 func_0016A4E8(Entry *arg0, s32 arg1)
{
    char path[256];
    s32 i;
    s32 found = 0;
    s32 missing = 0;

    memset(path, 0, 256);
    if (arg1 > 13)
        arg1 = 13;
    for (i = 0; i < arg1; i++) {
        s32 offset = D_003CA500.stride * i + i;
        s32 start = D_003CA500.count * 8;
        const char *name = (const char *)arg0 + (start + offset);
        func_00169FC8(name, path);
        if (*name != 0) {
            s32 handle;
            func_001661B8(0x6600);
            handle = func_001664C8(path, 1);
            func_001661B8(0x6601);
            if (handle < 0) {
                if (D_003CA514 == 0)
                    format_deci2_debug_output(D_0041B1B8, path);
                missing++;
            } else {
                arg0[i].handle = handle;
                found++;
                arg0[i].size = func_00169670(handle);
                if (D_003CA514 == 0)
                    format_deci2_debug_output(D_0041B1E0, name);
                func_001661B8(0x6800);
                func_00166530(handle);
                func_001661B8(0x6801);
                func_001661B8(0x6700);
                func_001664C8(path, D_003CA510);
                func_001661B8(0x6701);
            }
        }
    }
    if (D_003CA514 == 0)
        format_deci2_debug_output(D_0041B200, found);
    if (missing > 0 && D_003CA514 != 2)
        format_deci2_debug_output(D_0041B218, 10);
    return found;
}
