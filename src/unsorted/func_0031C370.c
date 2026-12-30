#include "m2c_prelude.h"

u8 * allocate_pool_block();
M2C_UNK memset_00125858();
u8 * register_tcb();
extern M2C_UNK D_00427720[];
extern M2C_UNK D_00427730[];
extern void func_0031C0E0();

typedef struct {
    s8 pad_0[0x8];
    s32 unk_8;
    s8 pad_C[0x2];
    s8 unk_E;
    s8 unk_F; s8 unk_10;
} S_temp_v0;

u8 *func_0031C370(s32 arg0, s16 arg1)
{
    S_temp_v0 *temp_v0;
    u8 *temp_s0;
    temp_s0 = register_tcb(&func_0031C0E0, 0, 0x2B00, 8, 2, &D_00427720);
    temp_v0 = (S_temp_v0 *)(*((u8 **)(temp_s0 + 0x30)) = allocate_pool_block(0x18, 0, D_00427730, 0x8B));
    memset_00125858(temp_v0, 0, 0x18);
    temp_v0->unk_8 = arg0;
    *((s16 *)(0xC + ((s8 *)temp_v0))) = arg1;
    temp_v0->unk_F = 1;
    temp_v0->unk_E = -1;
    temp_v0->unk_10 = 1;
    return temp_s0;
}
