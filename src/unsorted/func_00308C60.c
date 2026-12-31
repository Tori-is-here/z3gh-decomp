#include "m2c_prelude.h"

typedef struct Entry {
    u8 unknown_00[8];
    s16 character, player;
    f32 x, y;
} Entry;

typedef struct Board {
    u8 unknown_000[0x2EC];
    Entry entries[32];
} Board;

typedef struct Player {
    s8 character;
    u8 unknown_001[0xBBF];
} Player;

typedef struct Setup {
    s8 players;
    u8 unknown_001[0xBAF];
    Player selected[32];
} Setup;

extern Board *D_00428554;
extern s16 D_00422B30[];
extern u8 D_0046A5B8[];
extern Setup D_0057E940;
extern s8 D_00584B92[];
extern u32 advance_pseudorandom_state(s32);
extern s16 func_00308BA0(u64);

static inline void get_position(f32 *x, f32 *y, s32 index, s32 depth)
{
    s32 levels = D_00584B92[0];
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

static inline void clear_entries(Entry *entries, s32 count)
{
    s32 i;

    for (i = 0; i < count; i++)
        entries[i].character = -1;
}

static inline s32 find_free_entry(Entry *entries, s32 number)
{
    s32 i;

    for (i = 0; i <= number; i++) {
        if (entries[i].character != -1)
            number++;
    }
    return number;
}

static inline u64 get_choices(void)
{
    u64 choices = *(u64 *)D_0046A5B8;
    s32 i;

    for (i = 0; i < D_0057E940.players; i++)
        choices &= ~((u64)1 << D_00422B30[D_0057E940.selected[i].character]);
    return choices;
}

void func_00308C60(void)
{
    s32 count = 1 << D_00584B92[0];
    Entry *entries = D_00428554->entries;
    u64 choices;
    s32 i;
    s32 j;

    clear_entries(entries, count);
    for (i = 0; i < D_0057E940.players; i++) {
        s32 number = find_free_entry(entries, advance_pseudorandom_state(32) % (u32)(count - i));

        entries[number].character = D_0057E940.selected[i].character;
        entries[number].player = i;
    }
    choices = get_choices();
    for (j = 0; j < count; j++) {
        if (entries[j].character == -1) {
            entries[j].player = -1;
            entries[j].character = func_00308BA0(choices);
            choices &= ~((u64)1 << D_00422B30[entries[j].character]);
        }
        get_position(&entries[j].x, &entries[j].y, j, 0);
    }
}
