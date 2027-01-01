#include "common.h"

extern const char D_00414F50[];
extern const char D_00414F88[];
extern const char D_00414FA0[];
extern const char D_00414FB8[];

void kprintf(const char *, ...);
void Exit_001149D8(s32);
void func_00113CD8(s32, u32, u32, u32, u32);

typedef struct Entry {
    u32 mask;
    u32 high;
    u32 low[2];
} Entry;

typedef struct Table {
    s32 first;
    s32 second;
    s32 third;
    s32 wired;
    Entry *first_entries;
    Entry *second_entries;
    Entry *third_entries;
} Table;

extern Table D_003A3718;

s32 func_00113DB8(void)
{
    register s32 i __asm__("$25");
    Entry *entry;
    s32 limit;
    s32 j;
    u32 address;
    kprintf(D_00414F50, D_003A3718.first - 1, D_003A3718.first, D_003A3718.first + D_003A3718.second - 1,
            D_003A3718.first + D_003A3718.second,
            D_003A3718.first + D_003A3718.second + D_003A3718.third - 1);
    __asm__ volatile("mtc0 $0, $6\n\tsync.p");
    i = 0;
    limit = D_003A3718.first;
    if (limit >= 49) {
        kprintf(D_00414F88);
        Exit_001149D8(1);
    }
    for (entry = D_003A3718.first_entries; i < limit; i++) {
        func_00113CD8(i, entry->mask, entry->high, entry->low[0], entry->low[1]);
        entry++;
    }
    limit = i + D_003A3718.second;
    if (limit >= 49) {
        kprintf(D_00414FA0);
        Exit_001149D8(1);
    }
    for (entry = D_003A3718.second_entries; i < limit; i++) {
        func_00113CD8(i, entry->mask, entry->high, entry->low[0], entry->low[1]);
        entry++;
    }
    D_003A3718.wired = i;
    __asm__ volatile("mtc0 %0, $6\n\tsync.p" : : "r"(i));
    if (D_003A3718.third > 0) {
        limit = i + D_003A3718.third;
        if (limit >= 49) {
            kprintf(D_00414FB8);
            Exit_001149D8(1);
        }
        for (entry = D_003A3718.third_entries; i < limit; i++) {
            func_00113CD8(i, entry->mask, entry->high, entry->low[0], entry->low[1]);
            entry++;
        }
    }
    for (j = i; j < 48; j++)
        func_00113CD8(j, 0, 0xE0000000 + (j << 13), 0, 0);
    return i;
}
