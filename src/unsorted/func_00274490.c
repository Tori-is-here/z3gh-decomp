#include "m2c_prelude.h"
typedef struct Skill { u8 unknown_00[0xB]; u8 flags; u8 unknown_0C[0x1C]; } Skill;
typedef struct Entry { s32 skill; u8 unknown_4[3]; u8 flags; } Entry;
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
} Menu;
extern Menu *D_0042839C;
extern Skill g_character_action_metadata_records[];
extern u8 D_005510ED[][0xD6C0];
static inline s32 count_equipped(Menu *menu, s32 skill)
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
void func_00274490(Entry *entry, s32 number)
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
