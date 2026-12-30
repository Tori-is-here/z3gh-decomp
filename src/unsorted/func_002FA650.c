#include "m2c_prelude.h"

typedef struct {
    s16 state;
    s16 reserved_02;
    s16 phase;
    u8 reserved_06[0x16];
    f32 remaining;
} TransitionWork;
typedef void (*TransitionStep)(u8 *);
typedef struct {
    u8 prefix[0x1C];
    TransitionStep step;
    u8 pad_20[0x10];
    TransitionWork *work;
} TransitionTask;

extern f32 D_0042803C;
extern void func_002F8710(u8 *);
extern void func_002F9CC0(u8 *);

void func_002FA650(u8 *task_bytes)
{
    TransitionTask *task = (TransitionTask *)task_bytes;
    TransitionWork *work = task->work;
    f32 remaining;
    func_002F8710((u8 *)work);
    remaining = work->remaining - D_0042803C;
    work->remaining = remaining;
    if (remaining <= 0.0f) {
        work->state = 3;
        work->phase = 2;
        task->step = func_002F9CC0 == 0 ? 0 : func_002F9CC0;
    }
}
