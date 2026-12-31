#include "m2c_prelude.h"

typedef struct File {
    u8 unknown_00[4];
    s16 status;
    u8 unknown_06[0x42];
    s32 data;
    u8 unknown_4C[8];
    s32 size;
} File;

typedef struct Work {
    File *first;
    File *second;
    File *third;
    s16 state;
} Work;

typedef struct Task {
    u8 unknown_00[0x30];
    Work work;
} Task;

typedef struct PairRequest {
    s32 mode;
    s32 data[2];
    s32 sizes[2];
} PairRequest;

typedef struct Request {
    s32 mode;
    s32 data;
    s32 size;
    s32 unknown_C;
} Request;

extern s32 D_00427E18;
extern s32 D_00427FA8;
extern void func_00144CA0(PairRequest *);
extern void func_00144B50(Request *);
extern void func_00144E30(s32, s32);
extern void release_file_request(File *, s32);
extern void retire_tcb_record(Task *);

/* Passes three loaded files on in steps, then frees them and ends the task. */
void func_0031C4D0(Task *task)
{
    Work *work = &task->work;

    switch (work->state) {
    case 0:
        if (work->third->status == 3) {
            PairRequest request;

            request.mode = 1;
            request.data[1] = work->first->data;
            request.sizes[1] = work->first->size;
            request.data[0] = work->second->data;
            request.sizes[0] = work->second->size;
            func_00144CA0(&request);
            work->state++;
            return;
        }
        return;
    case 1:
        if (D_00427FA8 == 0) {
            Request request;

            request.mode = 1;
            request.data = work->third->data;
            request.size = work->third->size;
            func_00144B50(&request);
            work->state++;
            return;
        }
        return;
    case 2:
        if (D_00427FA8 == 0) {
            func_00144E30(10, 1);
            release_file_request(work->first, 0);
            release_file_request(work->second, 0);
            release_file_request(work->third, 0);
            work->state++;
            break;
        }
        return;
    case 3:
        D_00427E18 = 1;
        retire_tcb_record(task);
        break;
    }
}
