#include "m2c_prelude.h"
#include "task_callback.h"

typedef void (*OverlayTaskCallback)(u8 *);

typedef struct {
    u8 unused[0x0C];
    s32 requested;
    s32 current;
} OverlayTaskState;

extern void func_002C82D0(u8 *);

void func_002C83D0(u8 *task)
{
    OverlayTaskState *state = (OverlayTaskState *)(task + 0x30);
    s32 requested = state->requested;
    if (requested == -1)
        return;
    state->current = requested;
    *((TaskCallback *)(task + 0x1C)) = checked_callback(func_002C82D0);
}
