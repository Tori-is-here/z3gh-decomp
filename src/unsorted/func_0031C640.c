#include "m2c_prelude.h"

s32 queue_file_read_by_id();
s32 register_tcb(void *fn, s32 a1, s32 stack, s32 a3, s32 a4, void *a5);
extern s32 D_00427E18;
extern u8 D_00427740[];
extern void func_0031C4D0();

void func_0031C640(void) {
    u8 *temp_s0;

    temp_s0 = (u8 *)register_tcb(&func_0031C4D0, 0, 0x2000, 8, 2, D_00427740) + 0x30;
    M2C_FIELD(temp_s0, s32 *, 0) = queue_file_read_by_id(0xF92, 0, 0);
    M2C_FIELD(temp_s0, s32 *, 4) = queue_file_read_by_id(0xF93, 0, 0);
    M2C_FIELD(temp_s0, s32 *, 8) = queue_file_read_by_id(0xF94, 0, 0);
    M2C_FIELD(temp_s0, s16 *, 0xC) = 0;
    D_00427E18 = 0;
}
