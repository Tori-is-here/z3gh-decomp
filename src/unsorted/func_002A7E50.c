#include "m2c_prelude.h"

M2C_UNK func_002A6390();
M2C_UNK func_002A6720();
M2C_UNK func_002A6990();
void * allocate_pool_block();
M2C_UNK memset_00125858();
extern u8 D_00426110[];
extern void *D_0042847C;

void func_002A7E50(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *temp_s0;

    D_0042847C = allocate_pool_block(0x64, 0, &D_00426110, 0x9F);
    memset_00125858(D_0042847C, 0, 0x64);
    temp_s0 = D_0042847C;
    M2C_FIELD(temp_s0, s32 *, 0) = arg0;
    M2C_FIELD(temp_s0, s32 *, 4) = arg1;
    M2C_FIELD(temp_s0, s32 *, 8) = arg2;
    M2C_FIELD(temp_s0, s32 *, 0xC) = arg3;
    M2C_FIELD(temp_s0, s32 *, 0x10) = 0;
    if (M2C_FIELD(temp_s0, s32 *, 0) <= 0) {
        M2C_FIELD(temp_s0, s32 *, 0) = 1;
    }
    func_002A6990();
    func_002A6720();
    func_002A6390();
    M2C_FIELD(temp_s0, s32 *, 0x30) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x34) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x38) = 0x3F800000;
    M2C_FIELD(temp_s0, s32 *, 0x1C) = -1;
    M2C_FIELD(temp_s0, s32 *, 0x20) = -1;
    M2C_FIELD(temp_s0, s32 *, 0x40) = -1;
}
