#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK release_file_request();
M2C_UNK set_tcb_callback_slot_source();
extern void *D_00428480;
extern void func_002AD510();

void func_002AE120(void *arg0)
{
    void *temp_a0;
    s8 *new_var;
    temp_a0 = *((void **)(((s8 *)D_00428480) + 0x38));
    if (*((s16 *)(((s8 *)temp_a0) + 4)) != 3) {
        return;
    }
    new_var = D_00428480;
    *((void **)(new_var + 0x38)) = *((void **)(((s8 *)temp_a0) + 0x40));
    *((s32 *)(new_var + 0x3C)) = *((s32 *)(((s8 *)(*((void **)(((s8 *)temp_a0) + 0x40)))) + 0x50));
    *((void **)(((s8 *)temp_a0) + 0x40)) = 0;
    release_file_request(temp_a0, 0);
    *((s32 *)(new_var + 0xD4)) = 0;
    set_tcb_callback_slot_source(*((s32 *)new_var), *((s32 *)(new_var + 0x3C)));
    *((TaskCallback *)(((s8 *)arg0) + 0x1C)) = checked_callback(func_002AD510);
}
