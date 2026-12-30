#include "m2c_prelude.h"

typedef void (*TransitionStep)(void *);

typedef struct {
    u8 reserved_00[0x18];
    s16 phase;
    u8 reserved_1a[2];
    f32 remaining;
    u8 reserved_20[0x38];
    void *transfer;
} TransitionWork;

typedef struct {
    u8 reserved_00[0x1C];
    TransitionStep step;
    u8 reserved_20[0x10];
    TransitionWork *work;
} TransitionTask;

extern void func_002F8710(u8 *);
extern void func_002F7460(TransitionWork *, s32);
extern s16 func_002FCE30(void *);
extern void func_002FCE00(void *, void *);
extern void func_002FCF50(void *);
extern s16 func_002F8CD0(TransitionWork *, void *);
extern void func_002F8F40(u8 *);
extern void func_002F81B0(TransitionWork *);
extern void func_002ED860(unsigned long, s32);
extern void func_002ED840(s32, s32, s32);
extern void func_002F9940(void *);
extern void func_002F99C0(void *);
extern void func_002F9CC0(void *);

void func_002F9B80(TransitionTask *task)
{
    u8 parameters[0x28];
    TransitionWork *work = task->work;
    s16 state;
    TransitionStep next;
    func_002F8710((u8 *)work);
    func_002F7460(work, 1);
    state = func_002FCE30(work->transfer);
    switch (state) {
    case 6:
        func_002FCE00(work->transfer, parameters);
        func_002FCF50(work->transfer);
        work->transfer = 0;
        if (func_002F8CD0(work, parameters) < 0) {
            TransitionStep retry;
            work->remaining = 300.0f;
            if (func_002F9940 == 0)
                retry = 0;
            else
                retry = func_002F9940;
            task->step = retry;
            return;
        }
        func_002F8F40((u8 *)work);
        func_002F81B0(work);
        work->phase = 4;
        func_002ED860(0x3000, 0);
        func_002ED840(6, -1, 0);
        next = func_002F99C0;
        if (((s32)func_002F99C0) == 0)
            next = 0;
        task->step = next;
        return;

    case 7:
        func_002FCF50(work->transfer);
        work->transfer = 0;
        break;

    default:
        return;
    }

    if (func_002F9CC0 == 0)
        next = 0;
    else
        next = func_002F9CC0;
    task->step = next;
}
