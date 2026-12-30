#include "m2c_prelude.h"
#include <stddef.h>
typedef struct LevelUpState {
    u8 pad00[8];
    void *task;
    u32 flags;
    u8 pad10[0x114];
    s32 exercise_id;
    void *exercise_task;
    s32 exercise_state;
} LevelUpState;
typedef void (*LevelTaskCallback)(void *);
typedef char LevelUpStateLayout[(offsetof(LevelUpState,exercise_id)==0x124 && offsetof(LevelUpState,task)==8) ? 1 : -1];
extern LevelUpState *D_00428480;
extern s32 D_00428488, D_00427CB0, D_00427CB8;
extern const char D_004261D0[], D_004261C0[];
extern void func_002AC6B0(void *), func_002A86A0(void *);
extern void func_002AF560(void), func_002A1060(void);
extern void func_002B0A00(s32);
extern void *register_tcb(LevelTaskCallback, LevelTaskCallback,u32,u32,u32,const char *);

static inline void start_level_exercise(void)
{
    LevelUpState *record = D_00428480;
    if (record != 0) {
        record->flags |= 1;
        if (record->exercise_id >= 0) {
            record->exercise_task = register_tcb(func_002A86A0, 0, 0x8000, 0x4000, 0, D_004261C0);
            record->exercise_state = 0;
        }
    }
}
void func_002ACB00(void)
{
    s32 countdown = D_00428488;
    s32 level = D_00427CB0;
    s32 command;
    if (countdown > 0) {
        LevelUpState *record;
        func_002AF560();
        record = D_00428480;
        func_002A1060();
        record->task = register_tcb(func_002AC6B0, 0, 0x3000, 0x4000, 0, D_004261D0);
        return;
    }
    command = D_00427CB8;
    if (command == -1) {
        if (level != -1) {
            D_00427CB0 = -1;
            func_002B0A00(level);
            start_level_exercise();
        }
        return;
    }
    switch (command) {
    case (s32)0x40000003:
        D_00427CB8 = -1;
        func_002B0A00(command);
        start_level_exercise();
        break;
    case (s32)0x40000001:
    case (s32)0x40000005:
        D_00427CB8 = -1;
        func_002B0A00(command);
        start_level_exercise();
        break;
    case (s32)0x40000000:
    case (s32)0x40000004:
        D_00427CB8 = -1;
        func_002B0A00(command);
        start_level_exercise();
        break;
    case (s32)0x40000002:
        D_00427CB8 = -1;
        func_002B0A00(command);
        start_level_exercise();
        break;
    }
}
