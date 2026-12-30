#include "m2c_prelude.h"

M2C_UNK func_002BD700();
M2C_UNK func_00317DA0();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();

void func_00318F00(void *arg0) {
    s32 temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 *, 0x30);
    func_00317DA0(temp_s0);
    release_pool_block(temp_s0);
    retire_tcb_record(arg0);
    func_002BD700();
}
