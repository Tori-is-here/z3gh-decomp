#include "m2c_prelude.h"

typedef struct Entry {
    u8 unknown_00[4];
    s8 state;
    u8 unknown_05[2];
    s8 depth;
    u8 unknown_08[4];
    f32 x, y;
} Entry;

typedef struct Board {
    u8 unknown_000[0x2EC];
    Entry entries[32];
} Board;

extern Board *D_00428554;
extern u8 D_00584B90[], D_00584B91[], D_00584B92[];

static inline void get_position(f32 *x, f32 *y, s32 index, s32 depth)
{
    s32 levels = *(s8 *)D_00584B92;
    f32 left = ((1 << levels) - 1) * 100 + 400 + levels * 5;
    f32 top = 50.0f + ((levels + 1) * 100 + 136);
    s32 i;

    left /= -2.0f;
    top /= 2.0f;
    if (y)
        *y = top - 64.0f - 50.0f - depth * 100;
    for (i = 1; i <= depth; i++)
        left += (1 << (i - 1)) * 100 * 0.5f;
    if (x)
        *x = 200.0f + left + ((1 << depth) * 100) * (index >> depth);
}

void func_00307C80(void)
{
    s32 i;

    for (i = 0; i < 1 << *(s8 *)D_00584B92; i++) {
        Entry *entry;

        if (i == *(s8 *)D_00584B90 || i == *(s8 *)D_00584B91)
            continue;
        entry = &D_00428554->entries[i];
        if (entry->state == 1)
            get_position(&entry->x, &entry->y, i, entry->depth);
        if (entry->state == 4)
            entry->state = 5;
        if (entry->state == 5)
            get_position(&entry->x, &entry->y, i, 0);
    }
}
