#include "m2c_prelude.h"

typedef struct {
    u8 state;
    u8 reserved_01[0x53];
    f32 remaining;
} PresentationWork;

typedef struct {
    u8 reserved_00[0x1C];
    void (*step)(void);
    u8 reserved_20[0x10];
    PresentationWork *work;
} PresentationTask;

extern f32 D_0042803C;
extern void func_0027F4B0(u8 *);
extern void func_002809C0(void);

void func_002809D0(u8 *task_bytes)
{
    PresentationTask *task = (PresentationTask *)task_bytes;
    PresentationWork *work = task->work;
    f32 remaining;
    func_0027F4B0((u8 *)work);
    remaining = work->remaining - D_0042803C;
    work->remaining = remaining;
    if (remaining <= 0.0f) {
        work->state = 8;
        task->step = func_002809C0 == 0 ? 0 : func_002809C0;
    }
}
