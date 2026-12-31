#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Decoded {
    s16 numbers[10];
    s16 capsules[7];
    u16 code[36];
} Decoded;
typedef struct Selection {
    s8 character;
    s8 character_copy;
    s8 costume;
    s8 unknown_03;
    s8 level;
    s8 stats[7];
    s32 unknown_0C[3];
    s32 capsules[7];
} Selection;
typedef struct Work {
    u8 unknown_000[0xB4];
    s8 valid;
    s8 numbers[10];
    s8 unknown_0BF;
    s16 capsules[15];
    u8 unknown_0DE[2];
    Selection selection;
    void *message;
    u8 unknown_118[0x14];
    u16 code[36];
} Work;
typedef struct Task { u8 unknown_00[0x1C]; TaskCallback callback; u8 unknown_20[0x10]; Work *work; } Task;
extern s32 func_00301E00(Decoded *);
extern void func_002C7EB0(s32, s32, s32);
extern void func_002C56F0(Selection *, s32);
extern void func_002C56A0(s32, s32);
extern void *func_002FF8B0(s16);
extern void func_002FBAC0(void);
extern void func_002FBC10(void);
void func_002FB2F0(Task *task)
{
    Work *work = task->work;
    Decoded decoded;
    s32 i;
    Selection *selection;

    for (i = 0; i < 36; i++)
        decoded.code[i] = work->code[i];
    if (func_00301E00(&decoded) >= 0) {
        work->valid = 1;
        work->numbers[0] = decoded.numbers[0];
        work->numbers[1] = decoded.numbers[1];
        work->numbers[2] = decoded.numbers[2];
        work->numbers[3] = decoded.numbers[3];
        work->numbers[4] = decoded.numbers[4];
        work->numbers[5] = decoded.numbers[5];
        work->numbers[6] = decoded.numbers[6];
        work->numbers[7] = decoded.numbers[7];
        work->numbers[8] = decoded.numbers[8];
        work->numbers[9] = decoded.numbers[9];
        for (i = 0; i < 7; i++)
            work->capsules[i] = decoded.capsules[i];
        for (i = 7; i < 15; i++)
            work->capsules[i] = -1;
        work->numbers[2] = work->numbers[2] < 100 ? work->numbers[2] : 99;
        selection = &work->selection;
        work->selection.character = work->numbers[0];
        work->selection.character_copy = work->selection.character;
        work->selection.costume = work->numbers[1];
        work->selection.unknown_03 = 0;
        for (i = 0; i < 7; i++)
            work->selection.stats[i] = work->numbers[i + 3];
        work->selection.level = work->numbers[2];
        for (i = 0; i < 3; i++)
            work->selection.unknown_0C[i] = 0;
        for (i = 0; i < 7; i++)
            work->selection.capsules[i] = work->capsules[i];
        func_002C7EB0(work->selection.character_copy, work->selection.unknown_03, 1);
        func_002C56F0(selection, 0);
        func_002C56A0(0x5000, 0x80000);
        set_task_callback(task, func_002FBAC0);
    } else {
        work->message = func_002FF8B0(3);
        set_task_callback(task, func_002FBC10);
    }
}
