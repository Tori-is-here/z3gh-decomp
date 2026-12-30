#include "m2c_prelude.h"
#include "chooser_tcb.h"
#include "task_callback.h"

s64 func_00282AF0();
extern void func_00314840();

void func_00314990(tcb_record *task)
{
    void *arg0 = task;
    if (((s64)(func_00282AF0(M2C_FIELD(arg0, s32 *, 0x30)) << 0x38)) >> 0x38 < 4) {
        return;
    }
    M2C_FIELD(arg0, TaskCallback *, 0x1C) = checked_callback(func_00314840);
}
