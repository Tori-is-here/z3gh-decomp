#include "m2c_prelude.h"

typedef struct Setup { u8 unknown_00[0x24]; s32 flags; u8 unknown_28[2]; s16 motion; s16 priority; u8 unknown_2E[2]; } Setup;
typedef struct Global { u8 unknown_000[0x1B4]; void *first; s32 unknown_1B8; void *second; } Global;
typedef struct Mode { u8 unknown_00[0x2C]; s32 flags; s32 unknown_30; s16 stage; s16 character; } Mode;
typedef struct Task { u8 unknown_00[0x14]; s32 state; } Task;
extern Global *D_00427D24;
extern Mode *D_00427A54;
extern s32 D_0040F380[];
extern void set_record_word_0x38_to_minus_one(void *);
extern void func_002C5FB0(void **, Setup *);
extern void *memset(void *, s32, u32);
static inline void release_records(void)
{
    if (D_00427D24->first) {
        set_record_word_0x38_to_minus_one(D_00427D24->first);
        D_00427D24->first = 0;
    }
    if (D_00427D24->second) {
        set_record_word_0x38_to_minus_one(D_00427D24->second);
        D_00427D24->second = 0;
    }
}
static inline s32 stage_motion(Mode *mode)
{
    if (mode->character == 7 && mode->stage == 4)
        return D_0040F380[93];
    return D_0040F380[mode->character];
}
void func_002C68B0(Task *task)
{
    Mode *mode = D_00427A54;
    Setup setup;

    switch (task->state) {
    case 0:
        break;
    case 1:
        mode->flags |= 0x20;
        release_records();
        memset(&setup, 0, sizeof(Setup));
        setup.motion = stage_motion(D_00427A54);
        setup.priority = 7;
        setup.flags = 0x400020;
        func_002C5FB0(&D_00427D24->first, &setup);
        break;
    case 2:
        if (mode->flags & 0x20) {
            release_records();
            mode->flags &= ~0x20;
        }
        break;
    }
}
