#include "chooser_tcb.h"
#include "task_callback.h"

void func_003146C0(tcb_record *task)
{
    if (func_00318E30(*((u8 **)(((u8 *)task) + 0x34))) < 4) {
        return;
    }
    task->frame_callback = checked_callback(func_003145B0);
}
