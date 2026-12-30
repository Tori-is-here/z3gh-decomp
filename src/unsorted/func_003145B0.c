#include "chooser_tcb.h"
#include "dialog_tables.h"

extern u16 D_0058664E[];
extern void func_00314440(void *);

void func_003145B0(tcb_record *task)
{
    ChooserWork *work = (ChooserWork *)(&task->rest[1]);
    if (func_00318E10(*((u8 **)(((u8 *)task) + 0x34))) == 1) {
        ChooserFrame next;
        (work->side + work->scene)[0x11] = 1;
        next = func_00314540;
        if (next == 0)
            next = 0;
        else
            next = func_00314540;
        task->frame_callback = next;
        return;
    }
    if (func_00318E30(work->transition) != 5) {
        if ((*((u8 **)(((u8 *)work) + 8)))[0x10] != 2) {
            if (*((const u16 *)(((u8 *)D_0058664E) + work->side * 0xB8)) & 0x300) {
                work->request = 0;
                D_00578812[work->side] = 0;
                func_00318FC0(work->transition);
                {
                    void (*next)() = func_00314440;
                    if (!next)
                        next = 0;
                    task->frame_callback = next;
                }
            }
        }
    }
}
