#include "m2c_prelude.h"

typedef struct Skill {
    u8 unknown_00[0xB];
    u8 flags;
    u8 unknown_0C[0x1C];
} Skill;
typedef struct Entry {
    s32 skill;
    u8 unknown_4[3];
    u8 flags;
} Entry;
typedef struct Menu {
    s16 unknown_000[0x20];
    s32 mode;
    s32 port;
    s32 row;
    s32 selection;
    s32 last;
    s32 unknown_054;
    s32 count;
    u8 unknown_05C[8];
    s32 *equipped;
    u8 unknown_068[0xCC];
    s16 skills[0x254];
    s32 firsts[48];
    s32 lasts[48];
    Entry entries[11];
} Menu;
extern Menu *D_0042839C;
extern Skill g_character_action_metadata_records[];
extern u8 D_005510ED[][0xD6C0];
inline static s32 count_equipped(Menu *menu, s32 skill)
{
    s32 count = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (skill == menu->equipped[i]) {
            count++;
            break;
        }
    }

    return count;
}

static void func_00274490(Entry *entry, s32 number)
{
    Skill *skill = &g_character_action_metadata_records[number];
    entry->skill = number;
    if (D_0042839C->mode == 1) {
        entry->flags = 0;
        if (skill->flags & 1) {
            if (count_equipped(D_0042839C, number) > 0) {
                entry->flags |= 4;
                return;
            }
        } else {
            entry->flags |= 1;
            return;
        }
        if (D_005510ED[1 - D_0042839C->port][number] > 0)
            entry->flags |= 2;
    }
}

inline static s32 get_skill(s32 index)
{
    if (index < 0)
        return -1;
    if (index >= D_0042839C->count)
        return -1;
    return D_0042839C->skills[index];
}

inline static s32 get_previous(s32 number)
{
    s32 i;
    for (i = 1; i < D_0042839C->count; i++) {
        if (number == D_0042839C->skills[i])
            return D_0042839C->skills[i - 1];
    }

    return -1;
}

inline static s32 get_count(void)
{
    return D_0042839C->count;
}

inline static s32 get_next(s32 number)
{
    s32 i;
    Menu *menu = D_0042839C;
    if (0 < get_count() - 1) {
        i = 0;
        do {
            if (number == menu->skills[i])
                return *(&menu->skills[i] + 1);
            i++;
        } while (i < get_count() - 1);
    }
    return -1;
}

inline static s32 find_group_before(s32 group)
{
    s32 i;
    for (i = group - 1; i >= 0; i--) {
        if (D_0042839C->firsts[i] >= 0)
            return i;
    }

    return -1;
}

inline static s32 find_group_after(s32 group)
{
    s32 i;
    for (i = group + 1; i < 48; i++) {
        if (D_0042839C->firsts[i] >= 0)
            return i;
    }

    return -1;
}

inline static void find_group(void)
{
    s32 position;
    s32 i;
    D_0042839C->last = -1;
    position = D_0042839C->selection + D_0042839C->row;
    for (i = 0; i < 48; i++) {
        if (position < D_0042839C->firsts[i]) {
            D_0042839C->last = find_group_before(i);
            break;
        }
    }

    if (D_0042839C->last < 0)
        D_0042839C->last = 47;
}

inline static void fill_lasts(void)
{
    s32 i;
    for (i = 0; i < 48; i++) {
        if (i < D_0042839C->last) {
            if (D_0042839C->firsts[i] >= 0)
                D_0042839C->lasts[i] = D_0042839C->firsts[find_group_after(i)] - 1;
            else
                D_0042839C->lasts[i] = -1;
        } else if (i == D_0042839C->last) {
            D_0042839C->lasts[i] = D_0042839C->selection + D_0042839C->row;
        } else {
            D_0042839C->lasts[i] = D_0042839C->firsts[i];
        }
    }
}

void func_00274580(void)
{
    s32 number = get_skill(D_0042839C->selection);
    s32 i;
    if (D_0042839C->selection > 0)
        func_00274490(&D_0042839C->entries[0], get_previous(number));
    else
        func_00274490(&D_0042839C->entries[0], number);
    for (i = 1; i < 11; i++) {
        func_00274490(&D_0042839C->entries[i], number);
        number = get_next(number);
    }

    find_group();
    fill_lasts();
}
