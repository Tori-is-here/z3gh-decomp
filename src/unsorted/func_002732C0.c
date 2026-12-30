#include "m2c_prelude.h"

M2C_UNK func_00283130();
M2C_UNK func_002831D0();
M2C_UNK func_002BC840();
M2C_UNK release_file_request();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();
extern void *D_00428394;

void func_002732C0(void)
{
    u8 *temp_a0;
    s32 var_s1;
    s32 var_s0;
    func_002831D0(*((s32 *)(((s8 *)D_00428394) + 0x14)));
    func_00283130();
    func_002BC840();
    retire_tcb_record(*((s32 *)(((s8 *)D_00428394) + 0x10)));
    var_s1 = 0;
    var_s0 = 0;
    do {
        temp_a0 = (u8 *)(*((s32 *)(((u8 *)D_00428394) + var_s0)));
        if (temp_a0 != 0) {
            release_file_request(temp_a0, 0);
        }
        var_s0 += 4;
        var_s1 += 1;
    } while (var_s1 < 2);
    release_pool_block(D_00428394);
    D_00428394 = (void *)0;
}
