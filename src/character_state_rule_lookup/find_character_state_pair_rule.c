#include "m2c_prelude.h"
typedef struct CharacterStateRule CharacterStateRule;

/* 0x1cfc bytes; used by 1 functions; e.g. arg:001D89E0:arg0 */
struct CharacterStateRule {
    u8 pad_0[0x1354];
    s8 * unk_1354; /* 0x1354 */
    u8 pad_1358[0x9a0];
    s8 * unk_1CF8; /* 0x1cf8 */
};

u8 *find_character_state_pair_rule(CharacterStateRule *arg0, s32 arg1)
{
    s32 i;
    s8 *entry;
    s8 *rule;
    if (M2C_FIELD(M2C_FIELD(arg0, u8 **, 0xB80), s32 *, 0x50) == 0x69) {
        return NULL;
    }
    entry = M2C_FIELD(arg0, s8 **, 0x1CF8);
    for (i = 0; i < 0xC; i++, entry += 4) {
        rule = entry + 0x64;
        if (*rule == -1) {
            break;
        }
        if (*rule == M2C_FIELD(M2C_FIELD(arg0, void **, 0x1354), s32 *, 0xB9C)) {
            if (arg1 == -1 || arg1 == rule[1]) {
                return rule;
            }
            break;
        }
    }

    return NULL;
}
