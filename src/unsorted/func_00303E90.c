#include "m2c_prelude.h"

typedef struct Entry { s16 first; s16 enabled; s32 angle; } Entry;
typedef struct Work { u8 unknown_000[0xC]; s8 count; u8 unknown_00D[0x463]; Entry entries[1]; } Work;
void func_00303E90(Work *work)
{
    s16 left = work->count - 1;
    s16 low = 1;
    s16 number;
    s32 high;
    s32 step;
    s32 i;

    if (work->count < 6)
        step = 0x1200;
    else if (work->count < 8)
        step = 0x1200;
    else if (work->count < 10)
        step = 0x1000;
    else if (work->count < 12)
        step = 0xD00;
    else
        step = 0xB00;
    work->entries[0].angle = 0;
    work->entries[0].enabled = 1;
    high = left;
    for (number = 2; left > 0; number++, left--) {
        if (!(number & 1)) {
            Entry *entry = &work->entries[low];

            if (number <= 16) {
                entry->enabled = 1;
                entry->angle = (number >> 1) * step;
                low++;
            } else {
                entry->enabled = 0;
                entry->angle = 0;
                low++;
            }
        } else {
            Entry *entry = &work->entries[high];

            if (number <= 16) {
                entry->enabled = 1;
                entry->angle = 0x10000 - (number >> 1) * step;
                high--;
            } else {
                entry->enabled = 0;
                entry->angle = 0;
                low++;
            }
        }
    }
    for (i = 0; i < work->count; i++)
        work->entries[i].first = 1;
}
