#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Result { u8 unknown_000[0x262]; u8 choice; } Result;
typedef struct Menu { u8 unknown_00[0x30]; Result *result; } Menu;
typedef struct Work { u8 unknown_00[8]; Menu *menu; u8 unknown_0C[0x31]; u8 state; } Work;
typedef struct SaveData {
    u8 unknown_0000[0x90];
    u64 flags;
    u8 unknown_0098[0xC];
    u16 modes;
    s8 unknown_00A6;
    s8 unknown_00A7;
    s8 unknown_00A8;
    u8 unknown_00A9[0xD617];
} SaveData;
extern s32 D_004283D8[2];
extern SaveData D_00543C90[];
extern u64 D_0046A5B8[];
extern s32 D_0046A5C0[];
extern s8 D_0046A5C4[], D_0046A5C5[], D_0046A5C6[];
extern void func_0028D330(void *, s32);
extern void func_0028D360(void);
extern void func_00283B30(Work *);
extern void func_00283A90(Work *);
extern void func_002852D0(void *);
extern void func_00284AF0(), func_00285040();
static inline void merge_saves(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if ((D_004283D8[i] & 0x7FFF) == 4) {
            D_0046A5C0[0] |= D_00543C90[i].modes;
            D_0046A5B8[0] |= D_00543C90[i].flags;
            D_0046A5C4[0] |= D_00543C90[i].unknown_00A6;
            D_0046A5C5[0] |= D_00543C90[i].unknown_00A7;
            D_0046A5C6[0] |= D_00543C90[i].unknown_00A8;
        }
    }
}
void func_00284BE0(u8 *task)
{
    Work *work = *(Work **)(task + 0x38);
    Result *result = work->menu->result;

    merge_saves();
    func_0028D330(work->menu, D_0046A5C0[0]);
    func_00283B30(work);
    switch (result->choice) {
    case 1:
        work->state = 7;
        break;
    case 2:
    case 3:
        work->state = 8;
        break;
    case 4:
        work->state = 9;
        break;
    case 5:
        work->state = 10;
        break;
    }
    switch (work->state) {
    case 7:
    case 8:
        return;
    case 9:
        func_00283A90(work);
        set_task_callback(task, func_00284AF0);
        break;
    case 10:
        if (work->menu) {
            func_0028D360();
            work->menu = 0;
        }
        func_002852D0(task);
        set_task_callback(task, func_00285040);
        break;
    }
}
