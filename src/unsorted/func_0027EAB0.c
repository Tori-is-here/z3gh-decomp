#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_00271570();
s32 audio_routes_all_report_state_0_or_5();
extern void func_0027EC40();

void func_0027EAB0(void *arg0)
{
    M2C_FIELD(arg0, s32 *, 0x30) = (s32)(M2C_FIELD(arg0, s32 *, 0x30) + 1);
    if (!(audio_routes_all_report_state_0_or_5(1) & 5)) {
        return;
    }
    func_00271570(1);
    M2C_FIELD(arg0, TaskCallback *, 0x1C) = checked_callback(func_0027EC40);
}
