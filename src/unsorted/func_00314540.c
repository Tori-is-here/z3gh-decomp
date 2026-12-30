#include "chooser_tcb.h"

void func_00314540(tcb_record *task)
{
    ChooserWork *work = (ChooserWork *)&task->rest[1];
    if (func_00318E30(*(u8 **)((u8 *)task + 0x34)) == 4) {
        (work->side + work->scene)[0x11] = 0;
        task->frame_callback = func_003145B0 == 0 ? 0 : func_003145B0;
    }
}
