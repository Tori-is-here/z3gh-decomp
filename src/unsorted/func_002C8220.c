#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_00134600();
M2C_UNK func_002C7F80();
M2C_UNK queue_zbuf_register_update();
extern void func_002C82D0();

void func_002C8220(void *arg0)
{
    s32 temp_a0;
    void *temp_s0;
    temp_s0 = ((u8 *)arg0) + 0x30;
    if (!(*((u16 *)(((s8 *)arg0) + 0x3A)) & 1)) {
        func_00134600(0, 0);
    }
    if (*((u16 *)(((s8 *)temp_s0) + 0xA)) & 2) {
        queue_zbuf_register_update(0, 1);
    }
    func_002C7F80(temp_s0, 0);
    queue_zbuf_register_update(0, 0);
    temp_a0 = *((s64 *)(((s8 *)temp_s0) + 0xC));
    if (*((s32 *)(((s8 *)temp_s0) + 0x10)) != temp_a0) {
        *((s32 *)(((s8 *)temp_s0) + (0x10 & 0xFFFFFFFFu))) = temp_a0;
        *((TaskCallback *)(((s8 *)arg0) + 0x1C)) = checked_callback(func_002C82D0);
    }
}
