#include "common.h"

extern const char D_0041ACA8[];
extern const char D_0041ACC0[];
extern const char D_0041ACD8[];
extern const char D_0041ACF0[];

typedef struct Entry {
    s32 first;
    s32 size;
} Entry;

typedef struct Table {
    void *entries;
    s32 used;
    s32 count;
    s32 stride;
} Table;

typedef struct Info {
    Entry entry;
    s32 words[7];
} Info;

extern Table D_003C9F40;
extern char D_003CA068[];
extern s32 D_003C9F58;

void func_00168220(const char *, char *);
void func_001661B8(s32);
s32 func_00118B60(s32);
s32 func_00167600(Info *, const char *);
void format_deci2_debug_output(const char *, ...);

s32 func_00168710(Entry *arg0, s32 arg1)
{
    Info info;
    s32 i;
    s32 found = 0;
    s32 missing = 0;

    for (i = 0; i < arg1; i++) {
        const char *name = (const char *)arg0 + (D_003C9F40.count * 8 + (D_003C9F40.stride + 1) * i);
        if (*name != 0) {
            func_00168220(name, D_003CA068);
            func_001661B8(0x9400);
            while (func_00118B60(1) == 1) {
            }
            func_001661B8(0x9401);
            func_001661B8(0x9500);
            if (func_00167600(&info, D_003CA068) == 1) {
                func_001661B8(0x9501);
                found++;
                arg0[i].first = info.entry.first;
                arg0[i].size = info.entry.size;
                if (D_003C9F58 == 0)
                    format_deci2_debug_output(D_0041ACA8, name);
            } else {
                func_001661B8(0x9502);
                if (D_003C9F58 == 0)
                    format_deci2_debug_output(D_0041ACC0, name);
                missing++;
            }
        }
    }
    if (D_003C9F58 == 0)
        format_deci2_debug_output(D_0041ACD8, found);
    if (missing > 0 && D_003C9F58 != 2)
        format_deci2_debug_output(D_0041ACF0, 10);
    return found;
}
