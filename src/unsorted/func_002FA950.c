#include "m2c_prelude.h"

M2C_UNK func_002BD700();
M2C_UNK func_002F8B00();
M2C_UNK func_002FCE60();
M2C_UNK release_file_request();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();
extern u8 *D_00428548;

void func_002FA950(void)
{
    u8 *temp_a0_4;
    u8 *temp_a0_5;
    s32 temp_a0_6;
    u8 *temp_a0;
    u8 *temp_a0_2;
    u8 *temp_a0_3;
    u8 *temp_s0;
    u8 *temp_s1;
    temp_s0 = D_00428548;
    temp_s1 = M2C_FIELD(M2C_FIELD(temp_s0, u8 **, 0xC), u8 **, 0x30);
    func_002F8B00(temp_s1);
    temp_a0 = M2C_FIELD(temp_s1, u8 **, 0x240);
    if (temp_a0 != NULL) {
        release_pool_block(temp_a0);
    }
    temp_a0_2 = M2C_FIELD(temp_s1, u8 **, 0x244);
    if (temp_a0_2 != NULL) {
        release_pool_block(temp_a0_2);
    }
    temp_a0_3 = M2C_FIELD(temp_s1, u8 **, 0x248);
    if (temp_a0_3 != NULL) {
        release_pool_block(temp_a0_3);
    }
    release_pool_block(temp_s1);
    retire_tcb_record(M2C_FIELD(temp_s0, s32 *, 0xC));
    temp_a0_4 = (u8 *)M2C_FIELD(temp_s0, s32 *, 0);
    if (temp_a0_4 != 0) {
        release_file_request(temp_a0_4, 0);
    }
    temp_a0_5 = (u8 *)M2C_FIELD(temp_s0, s32 *, 4);
    if (temp_a0_5 != 0) {
        release_file_request(temp_a0_5, 0);
    }
    temp_a0_6 = M2C_FIELD(temp_s0, s32 *, 8);
    if (temp_a0_6 != 0) {
        release_file_request(temp_a0_6, 0);
    }
    release_pool_block(temp_s0);
    D_00428548 = NULL;
    func_002BD700();
    func_002FCE60();
}
