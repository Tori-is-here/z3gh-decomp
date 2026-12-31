#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Item { u8 unknown_00[0x10]; u8 kind; } Item;
typedef struct Work {
    s32 handle;
    void *request;
    Item *item;
    u8 unknown_0C;
    u8 side;
    u8 unknown_0E;
    u8 character;
    u8 costume;
} Work;
extern s16 D_00578816[];
extern u8 D_00543C2E[];
extern s16 func_00318E30(void *);
extern void func_00318F00(void *);
extern s16 func_002822F0(s32, s32);
extern s32 func_00283360(s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_00314990();
void func_00314440(u8 *task)
{
    Work *work = (Work *)(task + 0x30);
    s32 value;

    if (func_00318E30(work->request) == 7) {
        func_00318F00(work->request);
        work->request = 0;
        value = D_00578816[work->side];
        if (work->item->kind == 2) {
            *(s32 *)(task + 0x1C) = 0;
        } else {
            D_00543C2E[work->side] = work->side;
            work->handle = func_00283360(5, work->character, work->costume, -1, value & 0xFF, func_002822F0(work->side, 0) & 0xFF, 0, 3);
            set_task_callback(task, func_00314990);
        }
    }
}
