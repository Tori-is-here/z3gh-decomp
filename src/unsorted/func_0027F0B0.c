#include "m2c_prelude.h"

M2C_UNK func_002C84C0();
M2C_UNK cleanup_scene_runtime_mode_task();
M2C_UNK release_file_request();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_records_by_masks();
extern void *D_004283AC;

void func_0027F0B0(void)
{
    u8 *temp_a0;
    s32 new_var[2];
    *((s32 *)(((s8 *)(*((void **)(((s8 *)D_004283AC) + 0x24)))) + 0x34)) = 0;
    func_002C84C0(*((void **)(((s8 *)D_004283AC) + 0x24)));
    cleanup_scene_runtime_mode_task();
    retire_tcb_records_by_masks(0x200, 0x10, 0);
    new_var[1] = 0;
    new_var[0] = 0;
    do {
        temp_a0 = (u8 *)(*((s32 *)(((u8 *)D_004283AC) + new_var[0])));
        if (temp_a0 != 0) {
            release_file_request(temp_a0, 0);
        }
        new_var[0] += 4;
        new_var[1] += 1;
    } while (new_var[1] < 4);
    release_pool_block(D_004283AC);
    D_004283AC = (void *)0;
    D_004283AC = (void *)0;
}
