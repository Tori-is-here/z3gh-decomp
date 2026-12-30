#include "m2c_prelude.h"
#include "task_callback.h"
#include "mode_exit.h"

M2C_UNK func_00310810();
extern s32 g_mode_runtime_reset_word_004281F0;
extern s32 D_004281F8;
extern void dispatch_mode_0x12_followup();

void follow_mode_0x12_request(u8 *arg0)
{
    if (!leave_mode_if_requested() && g_mode_runtime_reset_word_004281F0 != -1) {
        M2C_FIELD(arg0, TaskCallback *, 0x1C) = checked_callback(dispatch_mode_0x12_followup);
        switch (g_mode_runtime_reset_word_004281F0) {
        case 17:
            func_00310810(D_004281F8);
            break;

        case 5:
            break;
        }
    }
}
