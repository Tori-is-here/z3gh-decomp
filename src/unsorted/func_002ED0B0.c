#include "m2c_prelude.h"

typedef struct LoadTask LoadTask;
typedef struct {
    u8 before_descriptor[0xC];
    s32 descriptor;
    u8 before_status[8];
    s32 status;
    u8 before_stage[4];
    s32 stage;
    u8 before_address[4];
    s32 address;
    s32 completion;
} LoadWork;
struct LoadTask {
    u8 head[0x1C];
    void (*callback)(LoadTask *);
    u8 before_work[0x10];
    LoadWork work;
};
extern s32 D_004283D0;
extern u8 D_00551380[], D_00543C90[];
extern void func_00294360(void);
extern s32 func_002943F0(s32, s32, s32, s32, s32, s32, s32, void *, s32);
extern void func_001F3590(void);
extern void func_002ED320(LoadTask *);

void func_002ED0B0(LoadTask *task)
{
    LoadWork *work = &task->work;
    s32 step;
    s32 page;
    s32 offset;
    if (task->work.status == 6) {
        work->status = 2;
    }
    if (D_004283D0 != 0) {
        switch (D_004283D0) {
        case 1:
            goto advance;

        case 2:

        case 3:

        case -1:
            break;

        default:
            goto advance;
        }

        func_00294360();
        work->status = 3;
        goto finish;
    advance:
        func_00294360();

        switch (work->stage) {
        case 0:
            func_002943F0(9, work->descriptor, 1, (s32)(((u8 *)work->address) + 0xD6C0), 0, 0, 0, D_00551380,
                         30);
            ++work->stage;
            return;

        case 1:
            work->status = 6;

        case 2:
            step = work->stage;
            page = step - 1;
            offset = page * 0xD6C0;
            func_002943F0(page + 9, work->descriptor, page, work->address + offset, 0, 0, 0,
                         D_00543C90 + offset + 0x30, 30);
            ++work->stage;
            return;

        case 3:
            work->stage = -1;
            work->status = 4;
            break;

        default:
            break;
        }

    finish:
        func_001F3590();

        func_00294360();
        work->completion = 0;
        task->callback = (func_002ED320 == 0) ? (0) : (func_002ED320);
    }
}
