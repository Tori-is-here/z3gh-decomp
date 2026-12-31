#include "m2c_prelude.h"

typedef struct Skill {
    u8 unknown_00[2];
    s16 kind;
    u8 unknown_04[2];
    s8 state;
    u8 unknown_07[0xD];
} Skill;
typedef struct SkillSet {
    u8 unknown_00[0xD4];
    Skill skills[8];
} SkillSet;
typedef struct Info {
    u8 unknown_00[0x12];
    s16 level;
} Info;
typedef struct Actor {
    u8 unknown_0000[0x1CF4];
    Info *info;
    SkillSet *skill_set;
    u8 unknown_1CFC[0x10];
    s8 levels[8];
} Actor;
typedef struct SkillData {
    u8 unknown_00[4];
    s8 needed;
    u8 unknown_05[0x5B];
} SkillData;
extern SkillData D_00400210[];

void func_001D86D0(Actor *actor)
{
    s32 i;
    Skill *skill = actor->skill_set->skills;

    for (i = 0; i < 8; i++, skill++) {
        s8 *level = &actor->levels[i];

        *level = actor->info->level;
        if (skill->state == 8)
            *level = 0;
        if (skill->kind == 0x5B && *level == 4)
            continue;
        if (*level >= D_00400210[skill->kind].needed)
            *level = 0;
    }
}
